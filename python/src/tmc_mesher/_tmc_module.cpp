#include <array>
#include <stdexcept>

#include <pybind11/numpy.h>
#include <pybind11/pybind11.h>
#include <pybind11/stl.h>

#include "MarchingCubes.h"

namespace py = pybind11;

namespace {

py::tuple marching_cubes_binding(py::array volume,
                                 const double iso_value,
                                 const std::array<double, 3>& spacing)
{
    py::array_t<double, py::array::c_style | py::array::forcecast> scalars(volume);
    auto buffer = scalars.request();
    if (buffer.ndim != 3) {
        throw std::invalid_argument("volume must be a 3D array");
    }

    const int nz = static_cast<int>(buffer.shape[0]);
    const int ny = static_cast<int>(buffer.shape[1]);
    const int nx = static_cast<int>(buffer.shape[2]);
    if (nx < 2 || ny < 2 || nz < 2) {
        throw std::invalid_argument("volume must have at least 2 samples per axis");
    }

    const double* data = static_cast<double*>(buffer.ptr);

    tmc::MarchingCubes mesher;
    mesher.compute_from_array(iso_value,
                              data,
                              nx,
                              ny,
                              nz,
                              spacing[0],
                              spacing[1],
                              spacing[2]);

    const auto& points = mesher.points();
    const auto triangles = mesher.triangles();

    const py::ssize_t vertex_count = static_cast<py::ssize_t>(points.size());
    py::array::ShapeContainer vertex_shape{ vertex_count, static_cast<py::ssize_t>(3) };
    py::array_t<double> vertices(vertex_shape);
    auto vertices_view = vertices.mutable_unchecked<2>();
    for (py::ssize_t i = 0; i < vertex_count; ++i) {
        vertices_view(i, 0) = points[static_cast<size_t>(i)][0];
        vertices_view(i, 1) = points[static_cast<size_t>(i)][1];
        vertices_view(i, 2) = points[static_cast<size_t>(i)][2];
    }

    const py::ssize_t face_count = static_cast<py::ssize_t>(triangles.size());
    py::array::ShapeContainer face_shape{ face_count, static_cast<py::ssize_t>(3) };
    py::array_t<int> faces(face_shape);
    auto faces_view = faces.mutable_unchecked<2>();
    for (py::ssize_t i = 0; i < face_count; ++i) {
        faces_view(i, 0) = triangles[static_cast<size_t>(i)][0];
        faces_view(i, 1) = triangles[static_cast<size_t>(i)][1];
        faces_view(i, 2) = triangles[static_cast<size_t>(i)][2];
    }

    return py::make_tuple(vertices, faces);
}

} // namespace

PYBIND11_MODULE(_tmc, m)
{
    m.doc() = "Bindings for the topologically correct marching cubes implementation";
    m.def("marching_cubes",
          &marching_cubes_binding,
          py::arg("volume"),
          py::arg("iso_value"),
          py::arg("spacing") = std::array<double, 3>{ 1.0, 1.0, 1.0 },
          R"doc(
Execute the tmc marching cubes algorithm on a dense scalar field.

Parameters
----------
volume:
    3-D numpy array with shape (nz, ny, nx). The array is copied into a
    contiguous double buffer before processing.
iso_value:
    Scalar isovalue used to extract the surface.
spacing:
    Physical spacing between samples along the x, y and z axes (default: 1).)doc");
}
