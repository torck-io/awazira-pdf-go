package awazirapdf

/*
#include <stdlib.h>
#include "awazira_pdf.h"
*/
import "C"

import (
	"unsafe"
)

// IndustrialPDF makes a document of the industrial add-on packages from its data as JSON and
// returns the PDF (awazira/pdf#1980). kind is package/document, such as "logistics/transport-labels",
// "trade/commercial-invoice", "chemicals/safety-data-sheet", "medical/udi-label",
// "aviation/easa-form-1" or "conformity/inspection-certificate". optionsJSON is "" for the
// defaults; the trade documents take the trade options ({"language":"german"}) and the logistics
// labels a label format ({"format":"A5"}). It fails with AWZ_ERROR_DATA when the data has problems,
// AWZ_ERROR_INVALID_ARGUMENT for an unknown kind and AWZ_ERROR_LICENSE without a licence that
// includes the industrial add-ons.
func IndustrialPDF(kind string, dataJSON string, optionsJSON string) ([]byte, error) {
	if err := checkAbi(); err != nil {
		return nil, err
	}
	name, err := cString(kind)
	if err != nil {
		return nil, err
	}
	defer C.free(unsafe.Pointer(name))
	data, err := cString(dataJSON)
	if err != nil {
		return nil, err
	}
	defer C.free(unsafe.Pointer(data))
	options, err := cOptional(optionsJSON)
	if err != nil {
		return nil, err
	}
	defer C.free(unsafe.Pointer(options))
	var out *C.uint8_t
	var length C.size_t
	if err := call(func() C.awz_status {
		return C.awz_industrial_pdf(name, data, options, &out, &length)
	}); err != nil {
		return nil, err
	}
	return takeBytes(out, length), nil
}
