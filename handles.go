package awazirapdf

/*
#include "awazira_pdf.h"
*/
import "C"

// liveHandleCount returns the number of live handles of the library: templates, documents,
// builders, pages, elements and signing batches that were created and not freed yet. The leak
// tests use it (awazira/pdf#1213); cgo is not allowed in _test.go files, so it lives here.
func liveHandleCount() int64 {
	return int64(C.awz_live_handle_count())
}
