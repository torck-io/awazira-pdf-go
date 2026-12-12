package awazirapdf

/*
#include <stdlib.h>
#include "awazira_pdf.h"
*/
import "C"

import (
	"unsafe"
)

// cBytes copies bytes into C memory; it returns nil and a no-op release for no bytes.
func cBytes(data []byte) (*C.uint8_t, func()) {
	if len(data) == 0 {
		return nil, func() {}
	}
	block := C.CBytes(data)
	return (*C.uint8_t)(block), func() { C.free(block) }
}

// CreatePeppolEnvelope creates the Peppol envelope (SBDH) of a business document and returns it
// as JSON in the form of the schema peppol-envelope-1.schema.json. The parties, the document type
// and the process come from the document: a Peppol invoice or credit note in UBL or CII, a
// self-billed document or an Invoice Response. The instance identifier is a new UUID and the
// creation time is now, in UTC. countryC1 is the country of the original sender, such as "BE".
func CreatePeppolEnvelope(payload []byte, countryC1 string) (string, error) {
	if err := checkAbi(); err != nil {
		return "", err
	}
	country, err := cString(countryC1)
	if err != nil {
		return "", err
	}
	defer C.free(unsafe.Pointer(country))
	data, release := cBytes(payload)
	defer release()
	var json *C.char
	var length C.size_t
	if err := call(func() C.awz_status {
		return C.awz_einvoice_envelope_create(data, C.size_t(len(payload)), country, &json, &length)
	}); err != nil {
		return "", err
	}
	return takeText(json, length), nil
}

// WritePeppolEnvelope writes the envelope JSON with its business document: the whole Peppol
// message. With contentJSON ({"kind":"binary","mimeType":"application/pdf"}) the payload is
// binary data or a text instead of an XML document; "" for an XML document. The same JSON and
// payload give the same bytes as .NET. It fails with AWZ_ERROR_DATA for malformed JSON and
// AWZ_ERROR_INVALID_ARGUMENT when the envelope breaks a fatal rule such as BR-SBDH-1.
func WritePeppolEnvelope(envelopeJSON string, payload []byte, contentJSON string) ([]byte, error) {
	if err := checkAbi(); err != nil {
		return nil, err
	}
	envelope, err := cString(envelopeJSON)
	if err != nil {
		return nil, err
	}
	defer C.free(unsafe.Pointer(envelope))
	content, err := cOptional(contentJSON)
	if err != nil {
		return nil, err
	}
	defer C.free(unsafe.Pointer(content))
	data, release := cBytes(payload)
	defer release()
	var out *C.uint8_t
	var length C.size_t
	if err := call(func() C.awz_status {
		return C.awz_einvoice_envelope_write(envelope, data, C.size_t(len(payload)), content, &out, &length)
	}); err != nil {
		return nil, err
	}
	return takeBytes(out, length), nil
}

// ReadPeppolEnvelope reads a Peppol message and returns JSON with envelope, valid, violations and
// either payload (an XML business document as text) or content (a binary or text payload, with its
// data in Base64; payload is then left out). Each violation has rule, severity, text (what the rule
// requires, in language: "en", "de" or "fr"; "" for English) and message. It fails with AWZ_ERROR_DATA when the XML is no envelope.
func ReadPeppolEnvelope(xml []byte, language string) (string, error) {
	if err := checkAbi(); err != nil {
		return "", err
	}
	code, err := cOptional(language)
	if err != nil {
		return "", err
	}
	defer C.free(unsafe.Pointer(code))
	data, release := cBytes(xml)
	defer release()
	var json *C.char
	var length C.size_t
	if err := call(func() C.awz_status {
		return C.awz_einvoice_envelope_read(data, C.size_t(len(xml)), code, &json, &length)
	}); err != nil {
		return "", err
	}
	return takeText(json, length), nil
}

// CheckPeppolEnvelope checks the envelope JSON against its business document or payload and
// returns JSON with valid and violations, each with the rule text in language.
func CheckPeppolEnvelope(envelopeJSON string, payload []byte, contentJSON string, language string) (string, error) {
	if err := checkAbi(); err != nil {
		return "", err
	}
	envelope, err := cString(envelopeJSON)
	if err != nil {
		return "", err
	}
	defer C.free(unsafe.Pointer(envelope))
	content, err := cOptional(contentJSON)
	if err != nil {
		return "", err
	}
	defer C.free(unsafe.Pointer(content))
	code, err := cOptional(language)
	if err != nil {
		return "", err
	}
	defer C.free(unsafe.Pointer(code))
	data, release := cBytes(payload)
	defer release()
	var json *C.char
	var length C.size_t
	if err := call(func() C.awz_status {
		return C.awz_einvoice_envelope_check(envelope, data, C.size_t(len(payload)), content, code, &json, &length)
	}); err != nil {
		return "", err
	}
	return takeText(json, length), nil
}

// ReadPeppolEnvelopeRulePacks reads a Peppol message as ReadPeppolEnvelope does, and checks
// BR-SBDH-1 to 4 with the Peppol release the rule pack options select, such as the pin
// "peppol=3.1.0". It fails with AWZ_ERROR_INVALID_ARGUMENT when the rule pack JSON, a pin or the
// date is not valid.
func ReadPeppolEnvelopeRulePacks(xml []byte, language string, rulePacks EInvoiceRulePackOptions) (string, error) {
	if err := checkAbi(); err != nil {
		return "", err
	}
	code, err := cOptional(language)
	if err != nil {
		return "", err
	}
	defer C.free(unsafe.Pointer(code))
	packs, pins, date, releasePacks, err := rulePacks.cStrings()
	defer releasePacks()
	if err != nil {
		return "", err
	}
	data, release := cBytes(xml)
	defer release()
	var json *C.char
	var length C.size_t
	if err := call(func() C.awz_status {
		return C.awz_einvoice_envelope_read_rule_packs(data, C.size_t(len(xml)), code, packs, pins, date, &json, &length)
	}); err != nil {
		return "", err
	}
	return takeText(json, length), nil
}

// CheckPeppolEnvelopeRulePacks checks the envelope JSON against its business document or payload as
// CheckPeppolEnvelope does, with the Peppol release the rule pack options select for BR-SBDH-1 to 4.
func CheckPeppolEnvelopeRulePacks(envelopeJSON string, payload []byte, contentJSON string, language string, rulePacks EInvoiceRulePackOptions) (string, error) {
	if err := checkAbi(); err != nil {
		return "", err
	}
	envelope, err := cString(envelopeJSON)
	if err != nil {
		return "", err
	}
	defer C.free(unsafe.Pointer(envelope))
	content, err := cOptional(contentJSON)
	if err != nil {
		return "", err
	}
	defer C.free(unsafe.Pointer(content))
	code, err := cOptional(language)
	if err != nil {
		return "", err
	}
	defer C.free(unsafe.Pointer(code))
	packs, pins, date, releasePacks, err := rulePacks.cStrings()
	defer releasePacks()
	if err != nil {
		return "", err
	}
	data, release := cBytes(payload)
	defer release()
	var json *C.char
	var length C.size_t
	if err := call(func() C.awz_status {
		return C.awz_einvoice_envelope_check_rule_packs(envelope, data, C.size_t(len(payload)), content, code, packs, pins, date, &json, &length)
	}); err != nil {
		return "", err
	}
	return takeText(json, length), nil
}

// CheckPeppolParticipant normalises and checks a Peppol participant identifier, such as
// "0208:0477.472.701", and returns JSON with the normalised id, scheme, value, uri, valid and
// violations. It is free. It fails with AWZ_ERROR_INVALID_ARGUMENT when the text is no
// scheme:value pair.
func CheckPeppolParticipant(id string, language string) (string, error) {
	if err := checkAbi(); err != nil {
		return "", err
	}
	value, err := cString(id)
	if err != nil {
		return "", err
	}
	defer C.free(unsafe.Pointer(value))
	code, err := cOptional(language)
	if err != nil {
		return "", err
	}
	defer C.free(unsafe.Pointer(code))
	var json *C.char
	var length C.size_t
	if err := call(func() C.awz_status {
		return C.awz_einvoice_participant_check(value, code, &json, &length)
	}); err != nil {
		return "", err
	}
	return takeText(json, length), nil
}
