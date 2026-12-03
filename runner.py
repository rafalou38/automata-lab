import eleve
import numba
import ctypes

# Code python
compiled = numba.cfunc(
    numba.types.int32(numba.types.int32, numba.types.int32)
)(eleve.gol)

compiled_address = compiled.address
assert compiled_address is not None

func_ptr = ctypes.CFUNCTYPE(
    ctypes.c_int32, ctypes.c_int32, ctypes.c_int32
)(compiled_address)


# Code C

# Chargement du code
lib = ctypes.CDLL("./labo.so")
lib.run_gol.argtypes = [ctypes.CFUNCTYPE(ctypes.c_int32, ctypes.c_int32, ctypes.c_int32), ctypes.c_float]


# Exécution du code C avec le pointeur de fonction python compilé
print(lib.run_gol(func_ptr, ctypes.c_float(eleve.vitesse)))