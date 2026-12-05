package awazirapdf

/*
#include <stdlib.h>
#include "awazira_pdf.h"

// The view calls, with the template handle as uintptr_t (see awazirapdf.go).
static awz_status go_einvoice_view_pdf(const uint8_t *xml, size_t length, uintptr_t t, const char *options, const uint8_t *font, size_t font_length, uint8_t **pdf, size_t *pdf_length) { return awz_einvoice_view_pdf(xml, length, (awz_template *)t, options, font, font_length, pdf, pdf_length); }
*/
import "C"

// ViewEInvoicePDF reads an invoice XML and returns its readable view as a PDF/A-3 file that is also
// PDF/UA-1, with the received XML attached as its source. tmpl is an AXT template of your own that
// binds the data of ViewEInvoiceData; nil for the built-in layout. optionsJSON holds the options as a
// JSON object, such as {"language":"de","validate":true}; "" for the defaults (see
// awz_einvoice_view_pdf). font is a TrueType or OpenType font: the built-in layout is set in it, and a
// template gets it for each standard face it still uses. The built-in layout without a font fails
// with AWZ_ERROR_INVALID_ARGUMENT. A locked feature: it reads the XML.
func ViewEInvoicePDF(xml []byte, tmpl *Template, optionsJSON string, font []byte) ([]byte, error) {
	if err := checkAbi(); err != nil {
		return nil, err
	}
	var handle C.uintptr_t
	if tmpl != nil {
		tmpl.lock.RLock()
		defer tmpl.lock.RUnlock()
		if tmpl.handle == 0 {
			return nil, ErrClosed
		}
		handle = tmpl.handle
	}
	options, err := cOptional(optionsJSON)
	if err != nil {
		return nil, err
	}
	defer free(options)
	var data, face *C.uint8_t
	if len(xml) > 0 {
		block := C.CBytes(xml)
		defer C.free(block)
		data = (*C.uint8_t)(block)
	}
	if len(font) > 0 {
		block := C.CBytes(font)
		defer C.free(block)
		face = (*C.uint8_t)(block)
	}
	var pdf *C.uint8_t
	var length C.size_t
	if err := call(func() C.awz_status {
		return C.go_einvoice_view_pdf(data, C.size_t(len(xml)), handle, options, face, C.size_t(len(font)), &pdf, &length)
	}); err != nil {
		return nil, err
	}
	return takeBytes(pdf, length), nil
}

// ViewEInvoiceHTML reads an invoice XML and returns its readable view as one HTML page, with the
// styles inline and no scripts. optionsJSON as for ViewEInvoicePDF.
func ViewEInvoiceHTML(xml []byte, optionsJSON string) (string, error) {
	return viewText(xml, optionsJSON, true)
}

// ViewEInvoiceData reads an invoice XML and returns the data an AXT template of the view binds, as
// JSON in the form of invoice-view-1.schema.json. optionsJSON as for ViewEInvoicePDF.
func ViewEInvoiceData(xml []byte, optionsJSON string) (string, error) {
	return viewText(xml, optionsJSON, false)
}

func viewText(xml []byte, optionsJSON string, html bool) (string, error) {
	if err := checkAbi(); err != nil {
		return "", err
	}
	options, err := cOptional(optionsJSON)
	if err != nil {
		return "", err
	}
	defer free(options)
	var data *C.uint8_t
	if len(xml) > 0 {
		block := C.CBytes(xml)
		defer C.free(block)
		data = (*C.uint8_t)(block)
	}
	var text *C.char
	var length C.size_t
	if err := call(func() C.awz_status {
		if html {
			return C.awz_einvoice_view_html(data, C.size_t(len(xml)), options, &text, &length)
		}
		return C.awz_einvoice_view_data(data, C.size_t(len(xml)), options, &text, &length)
	}); err != nil {
		return "", err
	}
	return takeText(text, length), nil
}
