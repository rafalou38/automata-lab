import eleve
import numba
import inspect
from numba.extending import register_jitable
import ctypes

# Code python
for function in vars(eleve).values():
    if inspect.isfunction(function) and function.__module__ == eleve.__name__:
        register_jitable(function)

compiled_rule = numba.cfunc(
    numba.types.int32(numba.types.int32, numba.types.int32)
)(eleve.gol)
assert compiled_rule.address is not None

rule_ptr = ctypes.CFUNCTYPE(
    ctypes.c_int32, ctypes.c_int32, ctypes.c_int32
)(compiled_rule.address)


compiled_initialize = numba.cfunc(
    numba.types.void(numba.types.int32, numba.types.int32, numba.types.CPointer(numba.types.int32))
)(eleve.initialiser_grille)
assert compiled_initialize.address is not None
initialize_ptr = ctypes.CFUNCTYPE(
    None, ctypes.c_int32, ctypes.c_int32, ctypes.POINTER(ctypes.c_int32)
)(compiled_initialize.address)  


# Code C

# Chargement du code
lib = ctypes.CDLL("./labo.so")
lib.run_gol.argtypes = [ctypes.CFUNCTYPE(ctypes.c_int32, ctypes.c_int32, ctypes.c_int32), ctypes.c_float]
lib.load_grid.argtypes = [ctypes.CFUNCTYPE(None, ctypes.c_int32, ctypes.c_int32, ctypes.POINTER(ctypes.c_int32))]


# Exécution du code C avec le pointeur de fonction python compilé
lib.load_grid(initialize_ptr)
lib.run_gol(rule_ptr, ctypes.c_float(eleve.vitesse))