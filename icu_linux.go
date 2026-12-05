//go:build linux

package awazirapdf

/*
#cgo LDFLAGS: -ldl
#include <dlfcn.h>
#include <stdlib.h>

static int go_icu_found(const char *name) {
	void *library = dlopen(name, RTLD_LAZY | RTLD_LOCAL);
	if (library == NULL) {
		return 0;
	}
	dlclose(library);
	return 1;
}
*/
import "C"

import "unsafe"

// icuFound reports whether the dynamic loader finds one of the ICU libraries.
func icuFound(names []string) bool {
	for _, name := range names {
		text := C.CString(name)
		found := C.go_icu_found(text) != 0
		C.free(unsafe.Pointer(text))
		if found {
			return true
		}
	}
	return false
}
