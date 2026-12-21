# rendimiento.md T2a: una partida como la de T1/L3 (scripts\capturar-ventana.ps1, carrera rapida, acelerar desde 192 s)
# con el A/B dentro de la misma partida (F1_AB, src\f1_overrides.cpp): ventanas de -Ventana segundos que alternan el
# modo 0 con los de -Modo (999 = ningun codigo lo mira: A/A). Despues: python -I scripts\ab\ab_resumen.py <out.log>.
# Uso: powershell -NoProfile -ExecutionPolicy Bypass -File scripts\ab\correr-ab.ps1 -Nombre ab1 [-Modo 999] [-Ventana 4]
# Salida en logs\rend-<Nombre>\: previo.txt, capturar.txt, captura-*.out/err.log, capturas, tarjetas\ (nuevas).
# PC compartido con la sesion de F1 06: toma el cerrojo con scripts/cerrojo-pc.sh (espera si es de F1-06), espera a que
# no haya otro ps2EntryRunner o compilacion y lo suelta al acabar, tambien si falla.
# CPU simulada lenta (multinucleo.md T4, el metodo de F1 06): -Afinidad '0xFF' (procesadores logicos del juego) y
# -FrecMaxMHz 1800 (PROCFREQMAX y PROCFREQMAX1, CA y CC, en una COPIA temporal del plan activo: powercfg
# /duplicatescheme, /setacvalueindex, /setactive; sin administrador). Al acabar, tambien si falla, vuelve al plan de
# antes y borra la copia; los comandos y su codigo van a plan.txt. frecuencia.csv: % de rendimiento del procesador
# (por 100 = frecuencia real frente a la nominal) cada 5 s durante la partida.
# -Extra: segundos de las capturas intermedias (las de capturar-ventana.ps1).
param(
    [string]$Nombre = 'ab1',
    [string]$Modo = '999',
    [double]$Ventana = 4,
    [double]$Desde = 150,
    [int]$Segundos = 480,
    [string]$Pulsar = '24:abajo,25:abajo,26:abajo,27:abajo,28:abajo,40:cruz,55:cruz,70:start,80:start,90:cruz,100:cruz,108:cruz,118:cruz,124:abajo,125:abajo,126:abajo,127:abajo,130:cruz,135:abajo,136:abajo,139:izquierda,140:izquierda,141:izquierda,145:cruz,150:cruz,184:cruz,192:cruz:290',
    [int]$EsperarLibre = 90,  # minutos de espera a que el PC quede libre
    [string]$Afinidad = '',
    [int]$FrecMaxMHz = 0,
    [string]$Extra = '190,215,300'
)
$ErrorActionPreference = 'Stop'
$raiz = Split-Path -Parent (Split-Path -Parent $PSScriptRoot)
Set-Location $raiz
$dir = Join-Path $raiz "logs\rend-$Nombre"
if (Test-Path (Join-Path $dir 'previo.txt')) { throw "Ya existe $dir" }
[void](New-Item -ItemType Directory -Force -Path $dir)
[void](New-Item -ItemType Directory -Force -Path (Join-Path $dir 'tarjetas'))

# Cerrojo compartido con la sesion de F1-06: scripts/cerrojo-pc.sh (creacion atomica, respeta y escribe los dos
# nombres de archivo). Espera hasta $EsperarLibre minutos; codigo 3 = sigue ocupado.
$bash = 'C:\Program Files\Git\bin\bash.exe'
$cerrojoSh = Join-Path $PSScriptRoot '..\cerrojo-pc.sh'
& $bash $cerrojoSh tomar "partida A/B $Nombre" ([int][math]::Ceiling(($Segundos + 60) / 60)) $EsperarLibre
if ($LASTEXITCODE -ne 0) { throw "No se pudo tomar el cerrojo del PC (codigo $LASTEXITCODE)" }
"{0:HH:mm:ss} cerrojo puesto" -f (Get-Date)
$ocupado = 'ps2EntryRunner|^cl$|^link$|^ninja$|^cmake$|^msbuild$'
$hasta = (Get-Date).AddMinutes($EsperarLibre)
while ($true) {
    $otros = @(Get-Process | Where-Object { $_.ProcessName -match $ocupado })
    if ($otros.Count -eq 0) { break }
    $motivo = ($otros | ForEach-Object { "$($_.ProcessName)($($_.Id))" }) -join ' '
    if ((Get-Date) -gt $hasta) { & $bash $cerrojoSh soltar; throw "El PC sigue ocupado: $motivo" }
    "{0:HH:mm:ss} esperando: {1}" -f (Get-Date), $motivo
    Start-Sleep -Seconds 120
}
$planTxt = Join-Path $dir 'plan.txt'
$planAntes = $null
$planCopia = $null
function PlanCmd([string[]]$argumentos) {
    $salida = & powercfg.exe @argumentos 2>&1 | Out-String
    $codigo = $LASTEXITCODE
    ("{0:HH:mm:ss} powercfg {1} -> {2} {3}" -f (Get-Date), ($argumentos -join ' '), $codigo, $salida.Trim()) |
        Out-File -Encoding utf8 -Append $planTxt
    if ($codigo -ne 0) { throw "powercfg $($argumentos -join ' ') fallo ($codigo): $salida" }
    $salida
}
try {
    if ($FrecMaxMHz -gt 0) {
        $planAntes = [regex]::Match((PlanCmd @('/getactivescheme')), '[0-9a-f]{8}-[0-9a-f-]{27}').Value
        $planCopia = [regex]::Match((PlanCmd @('/duplicatescheme', $planAntes)), '[0-9a-f]{8}-[0-9a-f-]{27}').Value
        if (-not $planAntes -or -not $planCopia) { throw 'No se pudo leer el plan activo o su copia' }
        [void](PlanCmd @('/changename', $planCopia, "F1-05 T4 temporal $FrecMaxMHz MHz"))
        foreach ($ajuste in 'PROCFREQMAX', 'PROCFREQMAX1') {
            foreach ($cmdIndice in '/setacvalueindex', '/setdcvalueindex') {
                [void](PlanCmd @($cmdIndice, $planCopia, 'SUB_PROCESSOR', $ajuste, "$FrecMaxMHz"))
            }
        }
        [void](PlanCmd @('/setactive', $planCopia))
    }
    $obj = "\Informaci$([char]0xF3)n del procesador"
    # Frecuencia real durante la partida (en otro proceso: termina solo a los $Segundos + 60 s).
    $muestras = [int][math]::Ceiling(($Segundos + 30) / 5)
    $csv = Join-Path $dir 'frecuencia.csv'
    $frecuencia = Start-Job -ScriptBlock {
        param($obj, $muestras, $csv)
        Get-Counter -Counter "$obj(*)\% de rendimiento del procesador" -SampleInterval 5 -MaxSamples $muestras -ErrorAction SilentlyContinue |
            ForEach-Object { foreach ($m in $_.CounterSamples) { '{0:HH:mm:ss};{1};{2}' -f $_.Timestamp, $m.InstanceName, [math]::Round($m.CookedValue, 1).ToString([Globalization.CultureInfo]::InvariantCulture) } } |
            Out-File -Encoding utf8 $csv
    } -ArgumentList $obj, $muestras, $csv
    $carga = try { ((Get-Counter -Counter "$obj(_Total)\% de utilidad del procesador" -SampleInterval 1 -MaxSamples 3).CounterSamples |
            Measure-Object -Property CookedValue -Average).Average } catch { -1 }
    @(
        ("{0:yyyy-MM-dd HH:mm:ss} {1}" -f (Get-Date), ((powercfg /getactivescheme) -join ' '))
        ("carga previa (3 s) = {0:N1} %" -f $carga)
        "F1_AB=$Ventana F1_AB_MODO=$Modo F1_AB_DESDE=$Desde Segundos=$Segundos Afinidad=$Afinidad FrecMaxMHz=$FrecMaxMHz"
        "PS2X_VIF1_ASINC=$env:PS2X_VIF1_ASINC PS2X_HASH_GIF=$env:PS2X_HASH_GIF F1_AB_FIJO=$env:F1_AB_FIJO"
        "ningun ps2EntryRunner ni compilacion abiertos al empezar"
    ) | Out-File -Encoding utf8 (Join-Path $dir 'previo.txt')

    $env:PS2X_GS = 'gpu'
    $env:PS2X_TRAZA_FOTOGRAMAS = '1'
    $env:PS2X_TARJETAS = "logs\rend-$Nombre\tarjetas"
    $env:F1_AB = "$Ventana"
    $env:F1_AB_MODO = $Modo
    $env:F1_AB_DESDE = "$Desde"
    # Un argumento vacio se pierde al pasar por powershell -File: -Afinidad solo si hay mascara.
    $afin = if ($Afinidad) { @('-Afinidad', $Afinidad) } else { @() }
    & powershell -NoProfile -ExecutionPolicy Bypass -File scripts\capturar-ventana.ps1 -Segundos $Segundos `
        -Salida "logs\rend-$Nombre\captura.png" -Extra $Extra -Pulsar $Pulsar @afin *>&1 |
        Out-File -Encoding utf8 (Join-Path $dir 'capturar.txt')
    $texto = Get-Content (Join-Path $dir 'capturar.txt') -Raw
    if ($texto -match 'Log: (.+?)\.out\.log') {
        $base = $Matches[1].Trim()
        foreach ($ext in '.out.log', '.err.log') {
            if (Test-Path "$base$ext") { Move-Item "$base$ext" $dir }
        }
    }
    $carga = try { ((Get-Counter -Counter "$obj(_Total)\% de utilidad del procesador" -SampleInterval 1 -MaxSamples 3).CounterSamples |
            Measure-Object -Property CookedValue -Average).Average } catch { -1 }
    ("carga al acabar (3 s) = {0:N1} %" -f $carga) | Out-File -Encoding utf8 -Append (Join-Path $dir 'previo.txt')
    Stop-Job $frecuencia -ErrorAction SilentlyContinue; Remove-Job $frecuencia -Force -ErrorAction SilentlyContinue
}
finally {
    if ($planCopia) {
        # Vuelta al plan de antes y fuera la copia, aunque algo haya fallado; si falla aqui, queda en plan.txt.
        try { [void](PlanCmd @('/setactive', $planAntes)) } catch { "AVISO: $($_.Exception.Message)" }
        try { [void](PlanCmd @('/delete', $planCopia)) } catch { "AVISO: $($_.Exception.Message)" }
        try { [void](PlanCmd @('/getactivescheme')) } catch { }
    }
    & $bash $cerrojoSh soltar
    "{0:HH:mm:ss} cerrojo quitado" -f (Get-Date)
}
Get-ChildItem $dir | Select-Object Name, Length | Format-Table -AutoSize | Out-String
