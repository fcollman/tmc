from __future__ import annotations

import pathlib

from pybind11.setup_helpers import Pybind11Extension, build_ext
from setuptools import setup

ROOT = pathlib.Path(__file__).parent.resolve()
MC_DIR = ROOT.parent / "mc"

ext_modules = [
    Pybind11Extension(
        "tmc_mesher._tmc",
        [
            "src/tmc_mesher/_tmc_module.cpp",
            str(MC_DIR / "MarchingCubes.cpp"),
        ],
        include_dirs=[str(MC_DIR)],
        cxx_std=17,
    )
]

setup(
    ext_modules=ext_modules,
    cmdclass={"build_ext": build_ext},
)
