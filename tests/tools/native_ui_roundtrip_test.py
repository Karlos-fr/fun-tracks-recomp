"""Contrôle du zéro exact et du rendu alpha du cycle HD → natif.

Origine : aucune ; ajout de la recomp.
"""

from pathlib import Path
import sys
import unittest

import numpy as np
from PIL import Image

sys.path.insert(0, str(Path(__file__).resolve().parents[2] / "tools"))
from native_ui_roundtrip import compare_rgb, render_native, quantize_palette


class NativeRoundtripTest(unittest.TestCase):
    """Interdit les égalités approximatives et la contamination des pixels transparents."""

    def test_one_channel_one_level_difference_is_not_zero(self) -> None:
        """Un seul niveau sur un seul canal doit empêcher l'égalité exacte."""
        reference = np.zeros((3, 4, 3), dtype=np.uint8)
        candidate = reference.copy()
        candidate[1, 2, 0] = 1
        report = compare_rgb(reference, candidate)
        self.assertFalse(report["exact_match"])
        self.assertEqual(report["different_pixels"], 1)
        self.assertEqual(report["different_channels"], 1)

    def test_rgba_is_composited_before_reduction(self) -> None:
        """Une demi-surface opaque sur rouge se moyenne avec le rouge, pas avec du noir."""
        svg = '<svg xmlns="http://www.w3.org/2000/svg" viewBox="0 0 1 1"><rect width=".5" height="1" fill="#00ff00"/></svg>'
        native, _ = render_native(svg, Image.new("RGB", (1, 1), (255, 0, 0)), 32)
        self.assertTrue(np.all(np.abs(native[0, 0].astype(int) - [128, 128, 0]) <= 1))

    def test_exact_solid_roundtrip_reaches_zero(self) -> None:
        """Un cas de référence représentable doit être déclaré exact."""
        svg = '<svg xmlns="http://www.w3.org/2000/svg" viewBox="0 0 2 2"><rect width="2" height="2" fill="#f0d101"/></svg>'
        native, _ = render_native(svg, Image.new("RGB", (2, 2), (181, 0, 0)), 16)
        target = np.full((2, 2, 3), [240, 209, 1], dtype=np.uint8)
        self.assertTrue(compare_rgb(target, native)["exact_match"])

    def test_palette_can_hide_a_difference_but_raw_comparison_keeps_it(self) -> None:
        """Les rapports brut et palette doivent rester distincts."""
        reference = np.array([[[240, 209, 1]]], dtype=np.uint8)
        candidate = np.array([[[239, 209, 1]]], dtype=np.uint8)
        palette = np.array([[240, 209, 1], [0, 0, 0]], dtype=np.uint8)
        self.assertFalse(compare_rgb(reference, candidate)["exact_match"])
        self.assertTrue(compare_rgb(reference, quantize_palette(candidate, palette))["exact_match"])


if __name__ == "__main__":
    unittest.main()
