"""Minimal example of running the Python interface.

Execute with:

    python -m tmc_mesher.examples.sphere

once the package has been built/installed (see README instructions).
"""

from __future__ import annotations

import numpy as np

from tmc_mesher import compute_isosurface


def main() -> None:
    grid_size = 32
    coords = np.linspace(-1.0, 1.0, grid_size, dtype=np.float64)
    z, y, x = np.meshgrid(coords, coords, coords, indexing="ij")
    volume = x**2 + y**2 + z**2
    iso_value = 0.5
    spacing = (2.0 / (grid_size - 1),) * 3

    vertices, faces = compute_isosurface(volume, iso_value, spacing=spacing)

    print(f"Generated {len(vertices)} vertices and {len(faces)} faces.")


if __name__ == "__main__":
    main()
