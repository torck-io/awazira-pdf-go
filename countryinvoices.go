package awazirapdf

/*
#include <stdlib.h>
#include "awazira_pdf.h"
*/
import "C"

// The country helpers for e-invoices (awazira/pdf#1826, #1812, #1829, #1850): Germany, the French
// e-reporting of Flux 10, Spanish Facturae and Portugal. An invoice is always in the EN 16931 JSON
// form of WriteEInvoiceJSON. The same input gives the bytes of .NET.

// twoTexts copies two texts for a call; the second is NULL when it is empty and optional is true.
// The release frees both.
func twoTexts(first, second string, optional bool) (*C.char, *C.char, func(), error) {
	a, err := cString(first)
	if err != nil {
		return nil, nil, nil, err
	}
	var b *C.char
	if optional {
		b, err = cOptional(second)
	} else {
		b, err = cString(second)
	}
	if err != nil {
		free(a)
		return nil, nil, nil, err
	}
	return a, b, func() { free(a); free(b) }, nil
}

// textCall runs a call that takes two texts and returns JSON.
func textCall(first, second string, optional bool, native func(a, b *C.char, json **C.char, length *C.size_t) C.awz_status) (string, error) {
	if err := checkAbi(); err != nil {
		return "", err
	}
	a, b, release, err := twoTexts(first, second, optional)
	if err != nil {
		return "", err
	}
	defer release()
	var json *C.char
	var length C.size_t
	if err := call(func() C.awz_status { return native(a, b, &json, &length) }); err != nil {
		return "", err
	}
	return takeText(json, length), nil
}

// bytesCall runs a call that takes two texts and returns bytes.
func bytesCall(first, second string, optional bool, native func(a, b *C.char, out **C.uint8_t, length *C.size_t) C.awz_status) ([]byte, error) {
	if err := checkAbi(); err != nil {
		return nil, err
	}
	a, b, release, err := twoTexts(first, second, optional)
	if err != nil {
		return nil, err
	}
	defer release()
	var out *C.uint8_t
	var length C.size_t
	if err := call(func() C.awz_status { return native(a, b, &out, &length) }); err != nil {
		return nil, err
	}
	return takeBytes(out, length), nil
}

// CheckGermanyInvoice checks an invoice for the mandatory data of § 14 (4) UStG that its structured
// part lacks and returns JSON with complete and findings, each with provision, terms, text (in
// language: "en", "de" or "fr"; "" for English), german, english and french.
func CheckGermanyInvoice(invoiceJSON, language string) (string, error) {
	return textCall(invoiceJSON, language, true, func(a, b *C.char, json **C.char, length *C.size_t) C.awz_status {
		return C.awz_einvoice_germany_check(a, b, json, length)
	})
}

// GermanyPartialPayments turns an invoice into a final invoice that deducts the partial payments
// of paymentsJSON (an array of invoiceNumber, issueDate, netAmount, vatRate and vatAmount) and
// returns the invoice JSON.
func GermanyPartialPayments(invoiceJSON, paymentsJSON string) (string, error) {
	return textCall(invoiceJSON, paymentsJSON, false, func(a, b *C.char, json **C.char, length *C.size_t) C.awz_status {
		return C.awz_einvoice_germany_partial_payments(a, b, json, length)
	})
}

// GermanyGrossPrices turns an invoice into a gross-price invoice with the items of itemsJSON
// (listReference, items and optionally itemList) and returns the invoice JSON.
func GermanyGrossPrices(invoiceJSON, itemsJSON string) (string, error) {
	return textCall(invoiceJSON, itemsJSON, false, func(a, b *C.char, json **C.char, length *C.size_t) C.awz_status {
		return C.awz_einvoice_germany_gross_prices(a, b, json, length)
	})
}

// WriteFranceEReportingTransactions writes a French e-reporting transmission of block 10.1
// (Flux 10) from the header JSON and a JSON array of invoices.
func WriteFranceEReportingTransactions(headerJSON, invoicesJSON string) ([]byte, error) {
	return bytesCall(headerJSON, invoicesJSON, false, func(a, b *C.char, out **C.uint8_t, length *C.size_t) C.awz_status {
		return C.awz_einvoice_france_ereporting_transactions(a, b, out, length)
	})
}

// WriteFranceEReportingPayments writes a French e-reporting transmission of block 10.2 (Flux 10)
// from the header JSON and a JSON array of payments.
func WriteFranceEReportingPayments(headerJSON, paymentsJSON string) ([]byte, error) {
	return bytesCall(headerJSON, paymentsJSON, false, func(a, b *C.char, out **C.uint8_t, length *C.size_t) C.awz_status {
		return C.awz_einvoice_france_ereporting_payments(a, b, out, length)
	})
}

// CheckFranceEReporting checks a Flux 10 transmission against the rules of Annex 7 and returns
// JSON with valid and violations, each with the rule text in language.
func CheckFranceEReporting(xml []byte, language string) (string, error) {
	if err := checkAbi(); err != nil {
		return "", err
	}
	code, err := cOptional(language)
	if err != nil {
		return "", err
	}
	defer free(code)
	data, release := cBytes(xml)
	defer release()
	var json *C.char
	var length C.size_t
	if err := call(func() C.awz_status {
		return C.awz_einvoice_france_ereporting_check(data, C.size_t(len(xml)), code, &json, &length)
	}); err != nil {
		return "", err
	}
	return takeText(json, length), nil
}

// WriteFacturae writes a Facturae 3.2.2 invoice from invoice JSON with the Facturae options JSON
// ("" for the defaults).
func WriteFacturae(invoiceJSON, optionsJSON string) ([]byte, error) {
	return bytesCall(invoiceJSON, optionsJSON, true, func(a, b *C.char, out **C.uint8_t, length *C.size_t) C.awz_status {
		return C.awz_einvoice_facturae_write(a, b, out, length)
	})
}

// readBytes runs a call that takes bytes and returns JSON.
func readBytes(input []byte, native func(data *C.uint8_t, size C.size_t, json **C.char, length *C.size_t) C.awz_status) (string, error) {
	if err := checkAbi(); err != nil {
		return "", err
	}
	data, release := cBytes(input)
	defer release()
	var json *C.char
	var length C.size_t
	if err := call(func() C.awz_status { return native(data, C.size_t(len(input)), &json, &length) }); err != nil {
		return "", err
	}
	return takeText(json, length), nil
}

// ReadFacturae reads a Facturae file and every invoice in it, as JSON.
func ReadFacturae(xml []byte) (string, error) {
	return readBytes(xml, func(data *C.uint8_t, size C.size_t, json **C.char, length *C.size_t) C.awz_status {
		return C.awz_einvoice_facturae_read(data, size, json, length)
	})
}

// ReadPortugalInvoice reads a Portuguese PDF invoice: the fiscal QR code with its ATCUD, the
// attached e-invoice and the problems, as JSON.
func ReadPortugalInvoice(pdf []byte) (string, error) {
	return readBytes(pdf, func(data *C.uint8_t, size C.size_t, json **C.char, length *C.size_t) C.awz_status {
		return C.awz_einvoice_portugal_read(data, size, json, length)
	})
}

// ComparePortugalInvoice compares invoice JSON with the payload of a Portuguese fiscal QR code and
// returns JSON with consistent and problems.
func ComparePortugalInvoice(invoiceJSON, qrPayload string) (string, error) {
	return textCall(invoiceJSON, qrPayload, false, func(a, b *C.char, json **C.char, length *C.size_t) C.awz_status {
		return C.awz_einvoice_portugal_compare(a, b, json, length)
	})
}
