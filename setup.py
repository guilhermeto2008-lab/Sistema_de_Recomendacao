from setuptools import setup
from pybind11.setup_helpers import Pybind11Extension, build_ext

ext_modules = [
    Pybind11Extension(
        "recomendacao",
        ["solver.cpp", "bindings.cpp", "Similaridade.cpp", "Recomendacao.cpp"],
        cxx_std=17,
    ),
]

setup(
    name="recomendacao",
    version="0.1.0",
    description="Sistema de recomendação integrado de C++ e python usando pybind11",
    ext_modules=ext_modules,
    cmdclass={"build_ext": build_ext},
    zip_safe=False,
)
