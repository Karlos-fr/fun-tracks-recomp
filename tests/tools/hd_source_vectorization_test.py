"""Régressions de l'extraction des calques et du verrouillage des traits droits.

Origine : aucune ; ajout de la recomp.
"""

from pathlib import Path
import sys
import unittest

import numpy as np
from PIL import Image

sys.path.insert(0, str(Path(__file__).resolve().parents[2] / "tools"))
from vectorize_hd_glyph import source_fields, straight_edges, snap_path


class SourceVectorizationTest(unittest.TestCase):
    """Vérifie que la référence fournit les formes et que le filtrage respecte les fûts."""

    def test_background_stays_transparent(self) -> None:
        """Le fond rouge ne doit pas devenir un aplat dans le glyphe vectoriel."""
        background = Image.new("RGB", (4, 4), (181, 0, 0))
        fields = source_fields(background.copy(), background)
        self.assertFalse(fields["face"].any())
        self.assertFalse(fields["ink"].any())

    def test_black_and_yellow_are_separated(self) -> None:
        """La face et l'encre sont estimées indépendamment des pixels de fond."""
        background = Image.new("RGB", (2, 1), (181, 0, 0))
        reference = Image.new("RGB", (2, 1))
        reference.putpixel((0, 0), (240, 209, 1))
        reference.putpixel((1, 0), (0, 0, 0))
        fields = source_fields(reference, background)
        self.assertEqual(fields["face"][0].tolist(), [1, 0])
        self.assertEqual(fields["ink"][0].tolist(), [1, 1])

    def test_straight_stem_is_restored_after_subpixel_transform(self) -> None:
        """Un fût original droit ne doit pas devenir flou ou ondulé au cours de l'ajustement."""
        field = np.zeros((10, 12))
        field[2:8, 5:9] = 1
        path = "M 4.7 3 C 4.7 4 4.7 5 4.7 6 Z"
        snapped = snap_path(path, straight_edges(field))
        self.assertEqual(snapped, "M 5.0000 3.0000 C 5.0000 4.0000 5.0000 5.0000 5.0000 6.0000 Z")


if __name__ == "__main__":
    unittest.main()
