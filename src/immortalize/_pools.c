#define Py_BUILD_CORE_MODULE 1

#include "Python.h"
#include "internal/pycore_interp.h"
#include "internal/pycore_obmalloc.h"

#if PY_VERSION_HEX < 0x030D0000 || PY_VERSION_HEX >= 0x03100000
#  error "immortalize supports Python 3.13 to 3.15"
#endif

#ifdef Py_GIL_DISABLED
#  error "immortalize does not support free-threaded Python"
#endif

#ifndef WITH_PYMALLOC
#  error "immortalize needs a Python built with pymalloc"
#endif

static PyObject *
seal_pages(PyObject *Py_UNUSED(module), PyObject *Py_UNUSED(args))
{
    struct _obmalloc_state *state = PyInterpreterState_Get()->obmalloc;
    Py_ssize_t sealed = 0;

    for (uint i = 0; i < NB_SMALL_SIZE_CLASSES; i++) {
        poolp pool = state->pools.used[i + i];

        while (pool != pool->nextpool) {
            poolp next = pool->nextpool;

            next->prevpool = pool->prevpool;
            pool->prevpool->nextpool = next;
            pool->nextpool = pool;
            pool->prevpool = pool;

            pool = next;
            sealed++;
        }
    }

    return PyLong_FromSsize_t(sealed);
}

static int
pools_exec(PyObject *Py_UNUSED(module))
{
    if (Py_Version != PY_VERSION_HEX) {
        PyErr_Format(
            PyExc_ImportError,
            "immortalize was built for Python %s but is running on Python %lu.%lu.%lu, "
            "rebuild it for this version",
            PY_VERSION,
            (Py_Version >> 24) & 0xff,
            (Py_Version >> 16) & 0xff,
            (Py_Version >> 8) & 0xff
        );
        return -1;
    }

    return 0;
}

static PyMethodDef pools_methods[] = {
    {
        "seal_pages",
        seal_pages,
        METH_NOARGS,
        PyDoc_STR(
            "seal_pages($module, /)\n--\n\n"
            "Keep new small objects out of partially used memory pools.\n\n"
            "Return the number of pools sealed."
        ),
    },
    {NULL, NULL, 0, NULL},
};

static PyModuleDef_Slot pools_slots[] = {
    {Py_mod_exec, pools_exec},
    {0, NULL},
};

static struct PyModuleDef pools_module = {
    .m_base = PyModuleDef_HEAD_INIT,
    .m_name = "immortalize._pools",
    .m_size = 0,
    .m_methods = pools_methods,
    .m_slots = pools_slots,
};

PyMODINIT_FUNC
PyInit__pools(void)
{
    return PyModuleDef_Init(&pools_module);
}
