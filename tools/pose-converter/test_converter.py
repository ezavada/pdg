"""Geometry and segmentation tests; no network, graphics context or pose assets needed."""
import argparse
import importlib.util
from pathlib import Path
import tempfile
import unittest

import cv2
import numpy as np

spec = importlib.util.spec_from_file_location('converter', Path(__file__).with_name('convert.py'))
converter = importlib.util.module_from_spec(spec)
spec.loader.exec_module(converter)


def options(**overrides):
    values = dict(background_threshold=245, close_size=1, subject_area=2,
                  ink_threshold=110, ink_contrast=45, minimum_area=1, tones=[245, 225])
    values.update(overrides)
    return argparse.Namespace(**values)


def fill_contains(polygon, x, y):
    # Independent even-odd ray test, including the doubled bridges through holes.
    inside = False
    for a, b in zip(polygon, polygon[1:] + polygon[:1]):
        if (a[1] > y) != (b[1] > y):
            crossing = a[0] + (y - a[1]) * (b[0] - a[0]) / (b[1] - a[1])
            if x < crossing:
                inside = not inside
    return inside


class ConverterTests(unittest.TestCase):
    def test_holes_and_nested_islands_keep_transparent_topology(self):
        mask = np.zeros((40, 40), np.uint8)
        mask[2:38, 2:38] = 1
        mask[8:32, 8:32] = 0
        mask[15:25, 15:25] = 1
        mask[17:23, 17:23] = 0
        polygons = converter.polygons(mask, 0)
        for x, y, expected in [(4, 4, True), (10, 10, False), (16, 16, True), (20, 20, False), (0, 0, False)]:
            self.assertEqual(any(fill_contains(p, x + .25, y + .25) for p in polygons), expected)

    def test_single_pixel_line_has_filled_area(self):
        mask = np.zeros((30, 30), np.uint8)
        mask[4:25, 10] = 1
        polygons = converter.polygons(mask, .5)
        self.assertTrue(any(fill_contains(p, 10.25, 12.25) for p in polygons))
        self.assertFalse(any(fill_contains(p, 12.25, 12.25) for p in polygons))

    def test_three_tones_are_aligned_and_ink_is_separate(self):
        gray = np.full((80, 80), 255, np.uint8)
        gray[10:70, 10:70] = 252
        gray[20:60, 20:40] = 235
        gray[20:60, 40:60] = 195
        cv2.rectangle(gray, (10, 10), (69, 69), 20, 2)
        masks = converter.extract_masks(gray, np.full_like(gray, 255), options())
        self.assertTrue(masks[0][15, 15])
        self.assertFalse(masks[1][15, 15])
        self.assertTrue(masks[1][30, 30])
        self.assertFalse(masks[2][30, 30])
        self.assertTrue(masks[2][30, 50])
        self.assertTrue(masks[3][10, 30])
        self.assertFalse(masks[3][30, 50])
        for mask in masks[1:]:
            self.assertFalse((mask & ~masks[0]).any())
        self.assertFalse(masks[2][11, 30], 'ink must not create a dark shade halo')

    def test_all_edges_seed_background_even_with_split_canvas(self):
        gray = np.full((40, 40), 255, np.uint8)
        gray[:, 20] = 0
        masks = converter.extract_masks(gray, np.full_like(gray, 255), options())
        self.assertFalse(masks[0][20, 2])
        self.assertFalse(masks[0][20, 35])
        self.assertTrue(masks[3][20, 20])

    def test_alpha_is_respected_and_specks_removed(self):
        gray = np.full((40, 40), 0, np.uint8)
        alpha = np.zeros_like(gray)
        alpha[10:30, 10:30] = 255
        masks = converter.extract_masks(gray, alpha, options())
        self.assertEqual(int(masks[0].sum()), 400)
        self.assertFalse(masks[3][0, 0])
        mask = np.zeros((20, 20), np.uint8)
        mask[3, 3] = 1
        mask[10:13, 10:13] = 1
        self.assertEqual(int(converter.remove_specks(mask, 2).sum()), 9)

    def test_output_retains_dots_in_names(self):
        self.assertEqual(converter.artifact_path(Path('pose.v2'), '.drawing.json'), Path('pose.v2.drawing.json'))


if __name__ == '__main__':
    unittest.main()
