"""Tests of ab_resumen.py's line patterns (portes-f106 T7, L14).

Run: python -I scripts/ab/test_ab_resumen.py
"""
import importlib.util
import pathlib
import unittest

_spec = importlib.util.spec_from_file_location("ab_resumen", pathlib.Path(__file__).with_name("ab_resumen.py"))
ab_resumen = importlib.util.module_from_spec(_spec)
_spec.loader.exec_module(ab_resumen)

# A [vif1:asinc] line as the runtime writes it since patch 0267 (t= after the tag).
NUEVA = "[vif1:asinc] t=11.0 activo=1 trabajos/s=5 ocupado=1.0% esperaEE=2.0% esperas/s=0 motivos=-"


class AsincTest(unittest.TestCase):
    def test_line_with_t_is_read(self):
        self.assertEqual(ab_resumen.ASINC.search(NUEVA).groups(), ("5", "1.0", "2.0"))

    def test_line_before_0267_without_t_is_read(self):
        self.assertEqual(ab_resumen.ASINC.search(NUEVA.replace("t=11.0 ", "")).groups(), ("5", "1.0", "2.0"))

    def test_inactive_line_is_not_counted(self):
        self.assertIsNone(ab_resumen.ASINC.search(NUEVA.replace("activo=1", "activo=0")))


if __name__ == "__main__":
    unittest.main()
