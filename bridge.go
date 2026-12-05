package awazirapdf

/*
#include <stdlib.h>
#include "awazira_pdf.h"
*/
import "C"

import (
	"encoding/json"
	"runtime"
	"unsafe"
)

// BridgeResult is what a coarse operation of BridgeCall gives: bytes, text or both.
type BridgeResult struct {
	// Data holds the bytes, such as the PDF file of "render" and "fill"; nil for an operation
	// that gives none.
	Data []byte
	// Text is JSON for every operation but "extract-text", which gives plain text.
	Text string
	// HasText is false for an operation that gives no text, such as "render".
	HasText bool
}

// BridgeCall runs a coarse operation of the browser package by name: "render", "check",
// "page-count", "extract-text", "extract-pages", "fields", "fill", "edit", "merge", "split" or
// "inspect". The browser package runs the same code, so the result has the same bytes.
//
// requestJSON is the request as a JSON object, or "" for none. pdf is the PDF file of the
// operations on a file, or nil for "render" and "check". The page "The coarse operations" of the
// documentation describes each request.
//
// A failure returns an *Error with the status, such as AWZ_ERROR_TEMPLATE, and the code of the
// browser package in Code, such as "template" or "invalid-pdf".
func BridgeCall(operation string, requestJSON string, pdf []byte) (BridgeResult, error) {
	if err := checkAbi(); err != nil {
		return BridgeResult{}, err
	}
	name, err := cString(operation)
	if err != nil {
		return BridgeResult{}, err
	}
	defer C.free(unsafe.Pointer(name))
	request, err := cOptional(requestJSON)
	if err != nil {
		return BridgeResult{}, err
	}
	defer C.free(unsafe.Pointer(request))
	var input *C.uint8_t
	if len(pdf) > 0 {
		block := C.CBytes(pdf)
		defer C.free(block)
		input = (*C.uint8_t)(block)
	}
	var data *C.uint8_t
	var dataLength C.size_t
	var text *C.char
	var textLength C.size_t
	var details *C.char
	if err := bridgeCall(func() C.awz_status {
		return C.awz_bridge_call(name, request, input, C.size_t(len(pdf)), &data, &dataLength, &text, &textLength, &details)
	}, &details); err != nil {
		return BridgeResult{}, err
	}
	result := BridgeResult{HasText: text != nil}
	if data != nil {
		result.Data = takeBytes(data, dataLength)
	}
	if text != nil {
		result.Text = takeText(text, textLength)
	}
	return result, nil
}

// bridgeCall is call for awz_bridge_call: on a failure it also takes the error JSON and its code.
func bridgeCall(native func() C.awz_status, details **C.char) error {
	runtime.LockOSThread()
	defer runtime.UnlockOSThread()
	status := native()
	if status == C.AWZ_OK {
		return nil
	}
	failure := &Error{
		Status:  int(status),
		Name:    C.GoString(C.awz_status_name(status)),
		Message: C.GoString(C.awz_last_error_message()),
	}
	if *details != nil {
		failure.Details = C.GoString(*details)
		C.awz_free(unsafe.Pointer(*details))
		*details = nil
		var parsed struct {
			Code string `json:"code"`
		}
		if json.Unmarshal([]byte(failure.Details), &parsed) == nil {
			failure.Code = parsed.Code
		}
	}
	return failure
}
