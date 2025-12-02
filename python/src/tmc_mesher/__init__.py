"""Python interface for the tmc marching cubes algorithm."""

from ._tmc import marching_cubes as compute_isosurface

__all__ = ["compute_isosurface"]
