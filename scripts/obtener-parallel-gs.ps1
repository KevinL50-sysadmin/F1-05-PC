# GS por GPU (copiado de F1 06; todo se escribe dentro de este proyecto): obtiene paraLLEl-GS fijado al commit cc6184a
# en third_party\parallel-gs (solo si falta: un clon que ya existe no se borra ni se resetea) con los submodulos que
# necesita su modo STANDALONE (Granite, volk y las cabeceras de Vulkan) y el glslang de Granite (compila
# compose_circuits.comp del puente), le aplica nuestros parches gpu\pgs_puente\parches-pgs\*.patch en orden (los ya
# aplicados se saltan; al clon que ya existe solo se le aplican parches, nunca se hace reset ni checkout) y compila
# nuestro puente pgs_puente.dll en build\pgs-puente con las herramientas portables (gpu\pgs_puente\compilar.cmd).
# Uso: powershell -NoProfile -ExecutionPolicy Bypass -File scripts\obtener-parallel-gs.ps1 [-SinCompilar]
param(
    [switch]$SinCompilar
)
$ErrorActionPreference = 'Stop'
$proyecto = Split-Path -Parent $PSScriptRoot
$clon = Join-Path $proyecto 'third_party\parallel-gs'
$url = 'https://github.com/Arntzen-Software/parallel-gs'
$commit = 'cc6184a'

function Ejecutar-Git {
    param([string]$Directorio, [string[]]$Argumentos)
    # git escribe su progreso por stderr: no es un error.
    $ErrorActionPreference = 'Continue'
    & git -C $Directorio @Argumentos 2>&1 | ForEach-Object { Write-Output "  $_" }
    $codigo = $LASTEXITCODE
    $ErrorActionPreference = 'Stop'
    if ($codigo -ne 0) { throw "git $($Argumentos -join ' ') fallo (codigo $codigo)" }
}

if (Test-Path -LiteralPath (Join-Path $clon 'gs\gs_interface.hpp')) {
    Write-Output "[parallel-gs] Ya existe $clon; no se descarga de nuevo."
    $actual = (& git -C $clon rev-parse --short=7 HEAD 2>$null)
    if ($actual -and $actual -ne $commit) {
        Write-Output "[parallel-gs] Aviso: el clon esta en $actual, no en $commit (no se cambia)."
    }
}
elseif (Test-Path -LiteralPath $clon) {
    throw "[parallel-gs] $clon existe pero no parece un clon de paraLLEl-GS; revisalo a mano (no se borra nada)."
}
else {
    Write-Output "[parallel-gs] Clonando $url en $clon..."
    New-Item -ItemType Directory -Force -Path (Split-Path -Parent $clon) | Out-Null
    Ejecutar-Git -Directorio $proyecto -Argumentos @('clone', '--no-checkout', $url, $clon)
    Ejecutar-Git -Directorio $clon -Argumentos @('checkout', $commit)
    # Los submodulos del modo STANDALONE (como checkout_submodules.sh del propio repositorio).
    Ejecutar-Git -Directorio $clon -Argumentos @('submodule', 'update', '--init', 'Granite')
    $granite = Join-Path $clon 'Granite'
    Ejecutar-Git -Directorio $granite -Argumentos @('submodule', 'update', '--init', 'third_party/volk',
        'third_party/khronos/vulkan-headers')
}

# glslang de Granite: lo usa gpu\pgs_puente\CMakeLists.txt para compilar compose_circuits.comp (en F1 06 se
# inicializo a mano). Solo si falta, tambien en un clon que ya existia.
$glslang = Join-Path $clon 'Granite\third_party\glslang'
if (-not (Test-Path -LiteralPath (Join-Path $glslang 'CMakeLists.txt'))) {
    Write-Output '[parallel-gs] Inicializando Granite\third_party\glslang...'
    Ejecutar-Git -Directorio (Join-Path $clon 'Granite') -Argumentos @('submodule', 'update', '--init',
        'third_party/glslang')
}

# Nuestros parches de paraLLEl-GS (salida 4x de la RESOLUCION, portes-f106 T6), en orden de nombre.
function Probar-Git {
    param([string]$Directorio, [string[]]$Argumentos)
    $ErrorActionPreference = 'Continue'
    & git -C $Directorio @Argumentos 2>&1 | Out-Null
    $codigo = $LASTEXITCODE
    $ErrorActionPreference = 'Stop'
    return ($codigo -eq 0)
}

$parches = Join-Path $proyecto 'gpu\pgs_puente\parches-pgs'
if (Test-Path -LiteralPath $parches) {
    foreach ($parche in (Get-ChildItem -LiteralPath $parches -Filter '*.patch' | Sort-Object Name)) {
        $ruta = $parche.FullName
        if (Probar-Git -Directorio $clon -Argumentos @('apply', '--reverse', '--check', $ruta)) {
            Write-Output "[parallel-gs] Parche $($parche.Name) ya aplicado; se salta."
        }
        elseif (Probar-Git -Directorio $clon -Argumentos @('apply', '--check', $ruta)) {
            Write-Output "[parallel-gs] Aplicando parche $($parche.Name)..."
            Ejecutar-Git -Directorio $clon -Argumentos @('apply', '--whitespace=nowarn', $ruta)
        }
        else {
            throw ("[parallel-gs] El parche $($parche.Name) no se puede aplicar a $clon (ni esta ya aplicado): " +
                'el clon tiene cambios que chocan con el o no esta en ' + $commit + '. Revisalo a mano (no se borra ni se resetea nada).')
        }
    }
}

if ($SinCompilar) { exit 0 }

Write-Output '[parallel-gs] Compilando build\pgs-puente\pgs_puente.dll...'
$cmd = Join-Path $proyecto 'gpu\pgs_puente\compilar.cmd'
& cmd.exe /c "`"$cmd`""
if ($LASTEXITCODE -ne 0) { throw "[parallel-gs] La compilacion de pgs_puente.dll fallo (codigo $LASTEXITCODE)." }
$dll = Join-Path $proyecto 'build\pgs-puente\pgs_puente.dll'
if (-not (Test-Path -LiteralPath $dll)) { throw "[parallel-gs] No se encuentra $dll tras compilar." }
Write-Output "[parallel-gs] Listo: $dll"
