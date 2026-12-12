package awazirapdf

/*
#include <stdlib.h>
#include "awazira_pdf.h"
*/
import "C"

import (
	"fmt"
	"unsafe"
)

// NationalInvoice is the XML of a national e-invoice and the report of the write.
type NationalInvoice struct {
	// XML is the written file, UTF-8.
	XML []byte
	// Report is the report as JSON: format, lossless, lost_terms, valid, violations and, for
	// FatturaPA, sdi_violations.
	Report string
}

// WriteNationalEInvoice writes a Polish FA(3) ("ksef-fa3") or Italian FatturaPA ("fatturapa")
// invoice from invoice data in the EN 16931 JSON form (awazira/pdf#1837, #1848). optionsJSON is a
// JSON object such as {"created_at":"2026-11-23T10:00:00+01:00"} for FA(3) or
// {"progressive_number":"00001"} for FatturaPA; "" for the defaults. The same JSON gives the same
// bytes as .NET. It fails with AWZ_ERROR_CONFORMANCE when the invoice breaks a rule of the format.
func WriteNationalEInvoice(format string, invoiceJSON string, optionsJSON string) (NationalInvoice, error) {
	if err := checkAbi(); err != nil {
		return NationalInvoice{}, err
	}
	name, err := cString(format)
	if err != nil {
		return NationalInvoice{}, err
	}
	defer C.free(unsafe.Pointer(name))
	invoice, err := cString(invoiceJSON)
	if err != nil {
		return NationalInvoice{}, err
	}
	defer C.free(unsafe.Pointer(invoice))
	options, err := cOptional(optionsJSON)
	if err != nil {
		return NationalInvoice{}, err
	}
	defer C.free(unsafe.Pointer(options))
	var out *C.uint8_t
	var outLength C.size_t
	var json *C.char
	var jsonLength C.size_t
	if err := call(func() C.awz_status {
		return C.awz_einvoice_national_write(name, invoice, options, &out, &outLength, &json, &jsonLength)
	}); err != nil {
		return NationalInvoice{}, err
	}
	return NationalInvoice{XML: takeBytes(out, outLength), Report: takeText(json, jsonLength)}, nil
}

// ReadNationalEInvoice reads a Polish FA(3) or Italian FatturaPA invoice (also a signed .xml.p7m)
// and returns JSON with the invoice in the EN 16931 JSON form, the elements the model does not
// hold (unread_elements) and the checks of the file. format is "ksef-fa3" or "fatturapa"; "" finds
// it from the root element of the XML.
func ReadNationalEInvoice(data []byte, format string) (string, error) {
	if err := checkAbi(); err != nil {
		return "", err
	}
	name, err := cOptional(format)
	if err != nil {
		return "", err
	}
	defer C.free(unsafe.Pointer(name))
	bytes, release := cBytes(data)
	defer release()
	var json *C.char
	var length C.size_t
	if err := call(func() C.awz_status {
		return C.awz_einvoice_national_read(name, bytes, C.size_t(len(data)), &json, &length)
	}); err != nil {
		return "", err
	}
	return takeText(json, length), nil
}

// PaymentCode builds or checks a payment or fiscal code and returns the result as JSON
// (awazira/pdf#1817). operation is "qr-bill-check", "portugal-fiscal-qr",
// "portugal-fiscal-qr-read", "ksef-invoice-url" or "ksef-certificate-url"; data is the invoice XML
// of the KSeF operations, nil for the others.
func PaymentCode(operation string, requestJSON string, data []byte) (string, error) {
	if err := checkAbi(); err != nil {
		return "", err
	}
	name, err := cString(operation)
	if err != nil {
		return "", err
	}
	defer C.free(unsafe.Pointer(name))
	request, err := cString(requestJSON)
	if err != nil {
		return "", err
	}
	defer C.free(unsafe.Pointer(request))
	bytes, release := cBytes(data)
	defer release()
	var json *C.char
	var length C.size_t
	if err := call(func() C.awz_status {
		return C.awz_payment_code(name, request, bytes, C.size_t(len(data)), &json, &length)
	}); err != nil {
		return "", err
	}
	return takeText(json, length), nil
}

// KsefSigningInput gets the bytes that a signer of the caller signs for the KSeF certificate code
// (KOD II): the UTF-8 bytes of the URL without "https://" and without the signature
// (awazira/pdf#2105). requestJSON has the members of "ksef-certificate-url" with certificate_serial
// instead of pkcs12 and password; xml is the invoice XML. Pass the signature to
// KsefCertificateURLSigned with the same request and XML. Another request or XML there gives a URL
// with a signature over other bytes, without an error.
func KsefSigningInput(requestJSON string, xml []byte) ([]byte, error) {
	if err := checkAbi(); err != nil {
		return nil, err
	}
	request, err := cString(requestJSON)
	if err != nil {
		return nil, err
	}
	defer C.free(unsafe.Pointer(request))
	bytes, release := cBytes(xml)
	defer release()
	var input *C.uint8_t
	var length C.size_t
	if err := call(func() C.awz_status {
		return C.awz_ksef_signing_input(request, bytes, C.size_t(len(xml)), &input, &length)
	}); err != nil {
		return nil, err
	}
	return takeBytes(input, length), nil
}

// KsefCertificateURLSigned builds the KSeF certificate code (KOD II) with the signature over the
// bytes of KsefSigningInput and returns the JSON of PaymentCode: url and hash.
func KsefCertificateURLSigned(requestJSON string, xml []byte, signature []byte) (string, error) {
	if err := checkAbi(); err != nil {
		return "", err
	}
	request, err := cString(requestJSON)
	if err != nil {
		return "", err
	}
	defer C.free(unsafe.Pointer(request))
	bytes, release := cBytes(xml)
	defer release()
	signed, releaseSignature := cBytes(signature)
	defer releaseSignature()
	var json *C.char
	var length C.size_t
	if err := call(func() C.awz_status {
		return C.awz_ksef_certificate_url(request, bytes, C.size_t(len(xml)), signed, C.size_t(len(signature)), &json, &length)
	}); err != nil {
		return "", err
	}
	return takeText(json, length), nil
}

// KsefCertificateURL builds the KSeF certificate code (KOD II) with a signer of the caller, for a
// key the library cannot read, such as a key in a hardware security module. sign gets the bytes to
// sign and returns the signature: RSASSA-PSS with SHA-256, or ECDSA P-256 with SHA-256 in the IEEE
// P1363 format (r and s of 32 bytes each). It returns the JSON of PaymentCode: url and hash.
func KsefCertificateURL(requestJSON string, xml []byte, sign func(input []byte) ([]byte, error)) (string, error) {
	if sign == nil {
		return "", fmt.Errorf("awazirapdf: KsefCertificateURL needs a signer")
	}
	input, err := KsefSigningInput(requestJSON, xml)
	if err != nil {
		return "", err
	}
	signature, err := sign(input)
	if err != nil {
		return "", fmt.Errorf("awazirapdf: the signer of the KSeF certificate code failed: %w", err)
	}
	return KsefCertificateURLSigned(requestJSON, xml, signature)
}
