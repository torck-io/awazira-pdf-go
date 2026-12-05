package awazirapdf

/*
#include <stdlib.h>
#include "awazira_pdf.h"
*/
import "C"

import (
	"unsafe"
)

// ReadInvoiceStatus reads an invoice status message: a Peppol Invoice Response or Message Level
// Response, a CDAR message or an SDI notification. It returns JSON with syntax
// ("peppol-invoice-response", "cdar", "sdi" or "peppol-mlr"), kind and message, the message in
// the form of the schema invoice-status-1.schema.json. It fails with AWZ_ERROR_DATA when the XML
// is not a status message the library can read.
func ReadInvoiceStatus(xml []byte) (string, error) {
	if err := checkAbi(); err != nil {
		return "", err
	}
	var data *C.uint8_t
	if len(xml) > 0 {
		block := C.CBytes(xml)
		defer C.free(block)
		data = (*C.uint8_t)(block)
	}
	var json *C.char
	var length C.size_t
	if err := call(func() C.awz_status {
		return C.awz_einvoice_status_read(data, C.size_t(len(xml)), &json, &length)
	}); err != nil {
		return "", err
	}
	return takeText(json, length), nil
}

// ReadAllInvoiceStatus reads every record of an invoice status message. A Croatian e-reporting
// request can hold up to 100 records; every other status message holds one. It returns a JSON
// array with one object per record, in the order of the file; each object is the JSON that
// ReadInvoiceStatus returns for one record. It fails as ReadInvoiceStatus.
func ReadAllInvoiceStatus(xml []byte) (string, error) {
	if err := checkAbi(); err != nil {
		return "", err
	}
	var data *C.uint8_t
	if len(xml) > 0 {
		block := C.CBytes(xml)
		defer C.free(block)
		data = (*C.uint8_t)(block)
	}
	var json *C.char
	var length C.size_t
	if err := call(func() C.awz_status {
		return C.awz_einvoice_status_read_all(data, C.size_t(len(xml)), &json, &length)
	}); err != nil {
		return "", err
	}
	return takeText(json, length), nil
}

// WriteInvoiceStatus writes an invoice status message from its JSON form (or the JSON of
// ReadInvoiceStatus) in a syntax: "peppol-invoice-response", "cdar" or "sdi". It fails with
// AWZ_ERROR_DATA for a malformed message and AWZ_ERROR_INVALID_ARGUMENT when the syntax cannot
// write it, for example without a field the syntax requires.
func WriteInvoiceStatus(messageJSON string, syntax string) ([]byte, error) {
	if err := checkAbi(); err != nil {
		return nil, err
	}
	message, err := cString(messageJSON)
	if err != nil {
		return nil, err
	}
	defer C.free(unsafe.Pointer(message))
	name, err := cString(syntax)
	if err != nil {
		return nil, err
	}
	defer C.free(unsafe.Pointer(name))
	var out *C.uint8_t
	var length C.size_t
	if err := call(func() C.awz_status {
		return C.awz_einvoice_status_write(message, name, &out, &length)
	}); err != nil {
		return nil, err
	}
	return takeBytes(out, length), nil
}

// WriteAllInvoiceStatus writes several invoice statuses in one message from a JSON array, one
// object per status as ReadAllInvoiceStatus returns them: a Spanish message ("spain-ubl") or a
// Croatian request ("croatia-ereporting"), up to 100 statuses. It fails with AWZ_ERROR_DATA for a
// malformed array and AWZ_ERROR_INVALID_ARGUMENT when the statuses cannot share one message.
func WriteAllInvoiceStatus(statusesJSON string, syntax string) ([]byte, error) {
	if err := checkAbi(); err != nil {
		return nil, err
	}
	statuses, err := cString(statusesJSON)
	if err != nil {
		return nil, err
	}
	defer C.free(unsafe.Pointer(statuses))
	name, err := cString(syntax)
	if err != nil {
		return nil, err
	}
	defer C.free(unsafe.Pointer(name))
	var out *C.uint8_t
	var length C.size_t
	if err := call(func() C.awz_status {
		return C.awz_einvoice_status_write_all(statuses, name, &out, &length)
	}); err != nil {
		return nil, err
	}
	return takeBytes(out, length), nil
}

// ReadInvoiceStatusAnswer reads the answer to a status call: of the Croatian Tax Administration to
// an e-reporting request, or the DocumentStatus of the Spanish SPFE, on its own or in its SOAP
// envelope. It returns JSON with syntax ("croatia-ereporting" or "spain-spfe"), kind and the
// fields of the answer. It fails with AWZ_ERROR_DATA when the XML is neither answer.
func ReadInvoiceStatusAnswer(xml []byte) (string, error) {
	if err := checkAbi(); err != nil {
		return "", err
	}
	var data *C.uint8_t
	if len(xml) > 0 {
		block := C.CBytes(xml)
		defer C.free(block)
		data = (*C.uint8_t)(block)
	}
	var json *C.char
	var length C.size_t
	if err := call(func() C.awz_status {
		return C.awz_einvoice_status_read_answer(data, C.size_t(len(xml)), &json, &length)
	}); err != nil {
		return "", err
	}
	return takeText(json, length), nil
}

// WriteSpfeHeader writes the SOAP envelope with the ebXML header of a call to a status service of
// the Spanish SPFE from JSON: timestamp, messageId, senderNif, action ("customer-party" or
// "supplier-party"), conversationId and payloadName. The body stays empty; attach the status
// message. It fails with AWZ_ERROR_DATA for malformed JSON.
func WriteSpfeHeader(headerJSON string) ([]byte, error) {
	if err := checkAbi(); err != nil {
		return nil, err
	}
	header, err := cString(headerJSON)
	if err != nil {
		return nil, err
	}
	defer C.free(unsafe.Pointer(header))
	var out *C.uint8_t
	var length C.size_t
	if err := call(func() C.awz_status {
		return C.awz_einvoice_status_write_spfe_header(header, &out, &length)
	}); err != nil {
		return nil, err
	}
	return takeBytes(out, length), nil
}

// InvoiceStatusConversion is the XML a status conversion wrote and its report as JSON, with what
// the target cannot carry in losses.
type InvoiceStatusConversion struct {
	XML    []byte
	Report string
}

// ConvertInvoiceStatus reads an invoice status message and writes it in another syntax
// ("peppol-invoice-response", "cdar" or "sdi"), with a report in a language: "en", "de" or "fr";
// "" for English. The report has report ("status-conversion"), version, language, source, target,
// lossless and losses, one sentence per dropped or changed field.
func ConvertInvoiceStatus(xml []byte, syntax string, language string) (InvoiceStatusConversion, error) {
	if err := checkAbi(); err != nil {
		return InvoiceStatusConversion{}, err
	}
	name, err := cString(syntax)
	if err != nil {
		return InvoiceStatusConversion{}, err
	}
	defer C.free(unsafe.Pointer(name))
	code, err := cOptional(language)
	if err != nil {
		return InvoiceStatusConversion{}, err
	}
	defer C.free(unsafe.Pointer(code))
	var data *C.uint8_t
	if len(xml) > 0 {
		block := C.CBytes(xml)
		defer C.free(block)
		data = (*C.uint8_t)(block)
	}
	var out *C.uint8_t
	var outLength C.size_t
	var json *C.char
	var jsonLength C.size_t
	if err := call(func() C.awz_status {
		return C.awz_einvoice_status_convert(data, C.size_t(len(xml)), name, code, &out, &outLength, &json, &jsonLength)
	}); err != nil {
		return InvoiceStatusConversion{}, err
	}
	return InvoiceStatusConversion{XML: takeBytes(out, outLength), Report: takeText(json, jsonLength)}, nil
}
