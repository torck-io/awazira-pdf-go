package awazirapdf

/*
#include <stdlib.h>
#include "awazira_pdf.h"

// The conformance calls, with handles as uintptr_t (see awazirapdf.go).
static awz_status go_document_conformance(uintptr_t d, char **json, size_t *length) { return awz_document_conformance((awz_document *)d, json, length); }
static awz_status go_document_validate(uintptr_t d, const char *standards, char **json, size_t *length) { return awz_document_validate((awz_document *)d, standards, json, length); }
static awz_status go_document_validate_with_options(uintptr_t d, const char *standards, int32_t recommendations, char **json, size_t *length) {
	awz_validate_options options = {0};
	options.size = sizeof options;
	options.recommendations = recommendations;
	return awz_document_validate_with_options((awz_document *)d, standards, &options, json, length);
}
static awz_status go_template_parse_with_conformance(const char *axt, const awz_conformance_options *options, uintptr_t *out) { return awz_template_parse_with_conformance(axt, options, (awz_template **)out); }
static awz_status go_document_convert(uintptr_t d, const awz_conformance_options *options, uint8_t **pdf, size_t *length, char **report, size_t *report_length) { return awz_document_convert((awz_document *)d, options, pdf, length, report, report_length); }
static awz_status go_document_einvoice(uintptr_t d, uint8_t **xml, size_t *length, char **json, size_t *json_length) { return awz_document_einvoice((awz_document *)d, xml, length, json, json_length); }
static awz_status go_document_einvoice_read(uintptr_t d, char **json, size_t *length) { return awz_document_einvoice_read((awz_document *)d, json, length); }
static awz_status go_document_create_einvoice(uintptr_t d, const uint8_t *xml, size_t xml_length, awz_einvoice_profile profile, const awz_conformance_options *options, uint8_t **pdf, size_t *length, char **report, size_t *report_length) { return awz_document_create_einvoice((awz_document *)d, xml, xml_length, profile, options, pdf, length, report, report_length); }
static awz_status go_document_create_einvoice_profile(uintptr_t d, const uint8_t *xml, size_t xml_length, const char *profile, const char *profiles_json, const awz_conformance_options *options, uint8_t **pdf, size_t *length, char **report, size_t *report_length) { return awz_document_create_einvoice_profile((awz_document *)d, xml, xml_length, profile, profiles_json, options, pdf, length, report, report_length); }
*/
import "C"

import (
	"sort"
	"strings"
	"unsafe"
)

// EInvoiceProfile is an e-invoice profile of ZUGFeRD 2.4 and 2.5.2 (Factur-X 1.08 and 1.09.2), XRechnung 3
// and Peppol BIS Billing 3.
type EInvoiceProfile int

// The e-invoice profiles. EInvoiceAuto, the zero value, takes the profile the XML names.
const (
	EInvoiceAuto      EInvoiceProfile = C.AWZ_EINVOICE_AUTO      // the profile the XML names
	EInvoiceMinimum   EInvoiceProfile = C.AWZ_EINVOICE_MINIMUM   // booking data only; the PDF is the legal invoice
	EInvoiceBasicWL   EInvoiceProfile = C.AWZ_EINVOICE_BASIC_WL  // header and totals without lines
	EInvoiceBasic     EInvoiceProfile = C.AWZ_EINVOICE_BASIC     // a simple invoice with lines
	EInvoiceEN16931   EInvoiceProfile = C.AWZ_EINVOICE_EN16931   // the European core invoice (COMFORT)
	EInvoiceExtended  EInvoiceProfile = C.AWZ_EINVOICE_EXTENDED  // EN 16931 with more fields
	EInvoiceXRechnung EInvoiceProfile = C.AWZ_EINVOICE_XRECHNUNG // the German rules on top of EN 16931
	EInvoicePeppol    EInvoiceProfile = C.AWZ_EINVOICE_PEPPOL    // Peppol BIS Billing 3: UBL only, plain XML, no PDF form
)

// EInvoiceSyntax is the XML syntax of an e-invoice.
type EInvoiceSyntax int

// The e-invoice syntaxes. SyntaxCII, the zero value, is the syntax of ZUGFeRD and Factur-X.
const (
	SyntaxCII         EInvoiceSyntax = C.AWZ_EINVOICE_SYNTAX_CII         // UN/CEFACT Cross Industry Invoice
	SyntaxUBL         EInvoiceSyntax = C.AWZ_EINVOICE_SYNTAX_UBL         // OASIS Universal Business Language 2.1
	SyntaxEbInterface EInvoiceSyntax = C.AWZ_EINVOICE_SYNTAX_EBINTERFACE // ebInterface 6.1, the Austrian syntax; EN 16931 profile only
)

// Conformance names the standards a file must meet, and what the library may use to meet them.
// PDF/A and PDF/X need every font embedded, so give Fonts by name or a FallbackFont for files
// with the standard fonts. PDF/X needs the printer profile of the print shop as OutputProfile.
type Conformance struct {
	PdfA                       string // the PDF/A level, such as PDF/A-2b; empty for none
	PdfUA                      string // the PDF/UA part, PDF/UA-1 or PDF/UA-2; empty for none
	FallbackFont               []byte // a TrueType or OpenType font to embed in place of every font the file does not embed
	Language                   string // for PDF/UA: the language, when the file has none
	Title                      string // for PDF/UA and PDF/X: the title, when the file has none
	RemoveForbiddenAttachments bool   // remove attached files the PDF/A level does not allow
	ReportOnly                 bool   // return a file that still fails, with the failures in the report
	PdfX                       string // the PDF/X part, PDF/X-4; empty for none. It cannot be combined with PDF/A-4 or PDF/UA-2
	OutputProfile              []byte // an ICC profile: the printer profile for PDF/X, the profile in place of sRGB for PDF/A
	OutputConditionIdentifier  string // the output condition identifier written with OutputProfile, such as FOGRA39
	OutputCondition            string // for PDF/X: a description of the printing condition
	// Fonts maps font names in the file, such as Helvetica or Arial,Bold, to a TrueType or
	// OpenType font. Each one is embedded in place of the font of that name, embedded or not.
	// Names compare case-insensitively, so two keys that differ only in case give
	// AWZ_ERROR_INVALID_ARGUMENT. Fonts not named here, and not embedded, use FallbackFont.
	Fonts map[string][]byte

	// IgnoreFontEmbeddingRestrictions embeds fonts whose licence restricts embedding anyway. Set
	// it only when you hold the right to embed those fonts.
	IgnoreFontEmbeddingRestrictions bool
	// ModificationDate is written to the document information and the XMP metadata, in ISO 8601
	// with an offset, such as 2026-11-03T10:00:00+01:00. It needs PdfA or PdfX, or an e-invoice.
	// Empty keeps the date of the file.
	ModificationDate string
	// XmpProperties are written into the XMP metadata by the PDF/A conversion. They need PdfA, or
	// an e-invoice.
	XmpProperties []XmpProperty
}

// XmpProperty is a property that the PDF/A conversion writes into the XMP metadata, such as
// XmpProperty{"urn:example:archive:1#", "arc", "Batch", "2026-11-A"}. Prefix and Name use ASCII
// letters, digits, _, - and ., start with a letter or _, and do not start with xml. Each namespace
// takes one prefix.
type XmpProperty struct {
	NamespaceURI string // the namespace of the schema
	Prefix       string // the prefix of the namespace, such as arc
	Name         string // the property name, such as Batch
	Value        string // the text value
}

// Converted is a file a conversion made, and what changed and the check, as JSON.
type Converted struct {
	PDF    []byte
	Report string
}

// EInvoice is an attached e-invoice: the bytes of the XML, and the facts as JSON.
type EInvoice struct {
	XML   []byte
	Facts string
}

// conformanceOptions is an awz_conformance_options struct in Go memory, with its strings and font
// in C memory, so the cgo pointer rules hold. Call free when the call is over.
type conformanceOptions struct {
	native C.awz_conformance_options
	blocks []unsafe.Pointer
}

func newConformanceOptions(options Conformance) (*conformanceOptions, error) {
	// A Go value starts with every byte zero, padding too, as the header asks.
	result := &conformanceOptions{}
	result.native.size = C.size_t(unsafe.Sizeof(result.native))
	texts := []struct {
		value  string
		target **C.char
	}{
		{options.PdfA, &result.native.pdfa},
		{options.PdfUA, &result.native.pdfua},
		{options.Language, &result.native.language},
		{options.Title, &result.native.title},
		{options.PdfX, &result.native.pdfx},
		{options.OutputConditionIdentifier, &result.native.output_condition_identifier},
		{options.OutputCondition, &result.native.output_condition},
		{options.ModificationDate, &result.native.modification_date},
	}
	for _, text := range texts {
		value, err := cOptional(text.value)
		if err != nil {
			result.free()
			return nil, err
		}
		if value != nil {
			result.blocks = append(result.blocks, unsafe.Pointer(value))
			*text.target = value
		}
	}
	if len(options.FallbackFont) > 0 {
		font := C.CBytes(options.FallbackFont)
		result.blocks = append(result.blocks, font)
		result.native.fallback_font = (*C.uint8_t)(font)
		result.native.fallback_font_length = C.size_t(len(options.FallbackFont))
	}
	if len(options.OutputProfile) > 0 {
		profile := C.CBytes(options.OutputProfile)
		result.blocks = append(result.blocks, profile)
		result.native.output_profile = (*C.uint8_t)(profile)
		result.native.output_profile_length = C.size_t(len(options.OutputProfile))
	}
	if err := result.setFonts(options.Fonts); err != nil {
		result.free()
		return nil, err
	}
	if options.RemoveForbiddenAttachments {
		result.native.remove_forbidden_attachments = 1
	}
	if options.ReportOnly {
		result.native.report_only = 1
	}
	if options.IgnoreFontEmbeddingRestrictions {
		result.native.ignore_font_embedding_restrictions = 1
	}
	if err := result.addXmpProperties(options.XmpProperties); err != nil {
		result.free()
		return nil, err
	}
	return result, nil
}

// setFonts puts the fonts by name into an awz_font_replacement array in C memory, in the order of
// their names. C memory keeps the cgo pointer rules: the struct in Go memory holds no Go pointer.
func (o *conformanceOptions) setFonts(fonts map[string][]byte) error {
	if len(fonts) == 0 {
		return nil
	}
	names := make([]string, 0, len(fonts))
	for name := range fonts {
		names = append(names, name)
	}
	sort.Strings(names)
	// calloc clears every byte, padding too, as the header asks.
	array := C.calloc(C.size_t(len(names)), C.size_t(C.sizeof_awz_font_replacement))
	if array == nil {
		return invalidArgument("no memory for the fonts")
	}
	o.blocks = append(o.blocks, array)
	entries := unsafe.Slice((*C.awz_font_replacement)(array), len(names))
	for i, name := range names {
		text, err := cString(name)
		if err != nil {
			return err
		}
		o.blocks = append(o.blocks, unsafe.Pointer(text))
		entries[i].size = C.size_t(C.sizeof_awz_font_replacement)
		entries[i].name = text
		if font := fonts[name]; len(font) > 0 {
			bytes := C.CBytes(font)
			o.blocks = append(o.blocks, bytes)
			entries[i].font = (*C.uint8_t)(bytes)
			entries[i].font_length = C.size_t(len(font))
		}
	}
	o.native.fonts = (*C.awz_font_replacement)(array)
	o.native.font_count = C.size_t(len(names))
	return nil
}

// addXmpProperties puts the properties into an awz_xmp_property array in C memory.
func (o *conformanceOptions) addXmpProperties(properties []XmpProperty) error {
	if len(properties) == 0 {
		return nil
	}
	var entry C.awz_xmp_property
	// calloc clears the array, padding too. cgo makes C.malloc panic when it fails, but C.calloc returns NULL.
	array := C.calloc(C.size_t(len(properties)), C.size_t(unsafe.Sizeof(entry)))
	if array == nil {
		status := C.awz_status(C.AWZ_ERROR_OUT_OF_MEMORY)
		return &Error{Status: int(status), Name: C.GoString(C.awz_status_name(status)), Message: "the Go binding ran out of memory"}
	}
	o.blocks = append(o.blocks, array)
	entries := unsafe.Slice((*C.awz_xmp_property)(array), len(properties))
	for i, property := range properties {
		entries[i].size = C.size_t(unsafe.Sizeof(entry))
		texts := []struct {
			value  string
			target **C.char
		}{
			{property.NamespaceURI, &entries[i].namespace_uri},
			{property.Prefix, &entries[i].prefix},
			{property.Name, &entries[i].name},
			{property.Value, &entries[i].value},
		}
		for _, text := range texts {
			value, err := cOptional(text.value)
			if err != nil {
				return err
			}
			if value != nil {
				o.blocks = append(o.blocks, unsafe.Pointer(value))
				*text.target = value
			}
		}
	}
	o.native.xmp_properties = (*C.awz_xmp_property)(array)
	o.native.xmp_property_count = C.size_t(len(properties))
	return nil
}

func (o *conformanceOptions) free() {
	for _, block := range o.blocks {
		C.free(block)
	}
	o.blocks = nil
}

// Conformance returns the PDF/A level, the PDF/UA part and the PDF/X part the document claims, as
// JSON: {"pdfa":"PDF/A-3b","pdfua":null,"pdfx":null}.
func (d *Document) Conformance() (string, error) {
	return d.json(func(h C.uintptr_t, json **C.char, length *C.size_t) C.awz_status { return C.go_document_conformance(h, json, length) })
}

// Validate checks the document against standards, such as "PDF/A-3b" and "PDF/UA-1", or against
// the standards it claims without any. It returns the report as JSON, also when the document fails.
// Without names, a document that claims no standard gives AWZ_ERROR_INVALID_ARGUMENT.
func (d *Document) Validate(standards ...string) (string, error) {
	names, err := cOptional(strings.Join(standards, ","))
	if err != nil {
		return "", err
	}
	defer free(names)
	return d.json(func(h C.uintptr_t, json **C.char, length *C.size_t) C.awz_status {
		return C.go_document_validate(h, names, json, length)
	})
}

// ValidateWithRecommendations checks the document as Validate does, and also lists the
// recommendations of the standards, each failure with "severity":"recommendation". They never
// make the document fail: valid counts the requirements only.
func (d *Document) ValidateWithRecommendations(standards ...string) (string, error) {
	names, err := cOptional(strings.Join(standards, ","))
	if err != nil {
		return "", err
	}
	defer free(names)
	return d.json(func(h C.uintptr_t, json **C.char, length *C.size_t) C.awz_status {
		return C.go_document_validate_with_options(h, names, 1, json, length)
	})
}

// ParseTemplateWithConformance parses and checks a template, with the fonts and the printing
// condition that the standards of its conformance="..." attribute need. The template names its
// standards, so options sets only Fonts, FallbackFont, OutputProfile, OutputConditionIdentifier,
// OutputCondition and IgnoreFontEmbeddingRestrictions; a standard, a title or a language fails
// with AWZ_ERROR_INVALID_ARGUMENT. A template with conformance="PDF/X-4" and no printer profile
// fails on render with AWZ_ERROR_CONFORMANCE.
func ParseTemplateWithConformance(axt string, options Conformance) (*Template, error) {
	if err := checkAbi(); err != nil {
		return nil, err
	}
	source, err := cString(axt)
	if err != nil {
		return nil, err
	}
	defer free(source)
	native, err := newConformanceOptions(options)
	if err != nil {
		return nil, err
	}
	defer native.free()
	t := &Template{}
	if err := call(func() C.awz_status { return C.go_template_parse_with_conformance(source, &native.native, &t.handle) }); err != nil {
		return nil, err
	}
	return t, nil
}

// Convert converts the document to PDF/A, PDF/UA or both, and returns the new file and the
// report. The document does not change.
func (d *Document) Convert(options Conformance) (Converted, error) {
	native, err := newConformanceOptions(options)
	if err != nil {
		return Converted{}, err
	}
	defer native.free()
	var pdf *C.uint8_t
	var report *C.char
	var length, reportLength C.size_t
	if err := d.with(func(h C.uintptr_t) C.awz_status {
		return C.go_document_convert(h, &native.native, &pdf, &length, &report, &reportLength)
	}); err != nil {
		return Converted{}, err
	}
	return Converted{PDF: takeBytes(pdf, length), Report: takeText(report, reportLength)}, nil
}

// EInvoice reads the attached e-invoice (ZUGFeRD, Factur-X or XRechnung). It returns nil when the
// document has none.
func (d *Document) EInvoice() (*EInvoice, error) {
	var xml *C.uint8_t
	var facts *C.char
	var length, factsLength C.size_t
	if err := d.with(func(h C.uintptr_t) C.awz_status {
		return C.go_document_einvoice(h, &xml, &length, &facts, &factsLength)
	}); err != nil {
		return nil, err
	}
	if facts == nil {
		return nil, nil
	}
	return &EInvoice{XML: takeBytes(xml, length), Facts: takeText(facts, factsLength)}, nil
}

// EInvoiceModel reads the attached e-invoice into the EN 16931 JSON form and checks it; "" without
// one. The JSON has file_name, relationship, is_viewing_copy and visual_totals_match, then the keys of
// ReadEInvoiceXML; warnings ends with the warnings about the PDF, such as a viewing copy.
func (d *Document) EInvoiceModel() (string, error) {
	var json *C.char
	var length C.size_t
	if err := d.with(func(h C.uintptr_t) C.awz_status {
		return C.go_document_einvoice_read(h, &json, &length)
	}); err != nil {
		return "", err
	}
	if json == nil {
		return "", nil
	}
	return takeText(json, length), nil
}

// CreateEInvoice makes a ZUGFeRD or Factur-X e-invoice of this visible invoice and an invoice XML
// (CII or UBL). The file becomes PDF/A-3: PDF/A-3b unless options.PdfA names another part 3 level.
// The document does not change.
func (d *Document) CreateEInvoice(xml []byte, profile EInvoiceProfile, options Conformance) (Converted, error) {
	native, err := newConformanceOptions(options)
	if err != nil {
		return Converted{}, err
	}
	defer native.free()
	var data *C.uint8_t
	if len(xml) > 0 {
		block := C.CBytes(xml)
		defer C.free(block)
		data = (*C.uint8_t)(block)
	}
	var pdf *C.uint8_t
	var report *C.char
	var length, reportLength C.size_t
	if err := d.with(func(h C.uintptr_t) C.awz_status {
		return C.go_document_create_einvoice(h, data, C.size_t(len(xml)), C.awz_einvoice_profile(profile), &native.native, &pdf, &length, &report, &reportLength)
	}); err != nil {
		return Converted{}, err
	}
	return Converted{PDF: takeBytes(pdf, length), Report: takeText(report, reportLength)}, nil
}

// CreateEInvoiceProfile makes a hybrid e-invoice PDF of this visible invoice and an invoice XML in a
// profile of the registry, named by its identifier: "en16931", "xrechnung" or a profile of your own
// in profilesJSON (the format of EInvoiceProfiles); "" for the profile the XML names. profilesJSON
// is "" for the shipped profiles only. The XML is attached with the file name and relationship of
// the profile, and the report also has profile_id. The options are those of CreateEInvoice. It
// fails with AWZ_ERROR_INVALID_ARGUMENT for an unknown profile or one without a PDF form with CII.
func (d *Document) CreateEInvoiceProfile(xml []byte, profile string, profilesJSON string, options Conformance) (Converted, error) {
	native, err := newConformanceOptions(options)
	if err != nil {
		return Converted{}, err
	}
	defer native.free()
	id, err := cOptional(profile)
	if err != nil {
		return Converted{}, err
	}
	defer C.free(unsafe.Pointer(id))
	profiles, err := cOptional(profilesJSON)
	if err != nil {
		return Converted{}, err
	}
	defer C.free(unsafe.Pointer(profiles))
	var data *C.uint8_t
	if len(xml) > 0 {
		block := C.CBytes(xml)
		defer C.free(block)
		data = (*C.uint8_t)(block)
	}
	var pdf *C.uint8_t
	var report *C.char
	var length, reportLength C.size_t
	if err := d.with(func(h C.uintptr_t) C.awz_status {
		return C.go_document_create_einvoice_profile(h, data, C.size_t(len(xml)), id, profiles, &native.native, &pdf, &length, &report, &reportLength)
	}); err != nil {
		return Converted{}, err
	}
	return Converted{PDF: takeBytes(pdf, length), Report: takeText(report, reportLength)}, nil
}

// ConvertEInvoiceXML reads an invoice XML (CII, UBL or ebInterface 4.3 to 6.1) and writes it again
// with a profile and a syntax, for example a CII invoice as XRechnung or Peppol in UBL (Peppol is
// UBL only). ebInterface is written as version 6.1, for the EN 16931 profile only. It fails
// with AWZ_ERROR_CONFORMANCE when the invoice breaks a rule of the profile.
func ConvertEInvoiceXML(xml []byte, profile EInvoiceProfile, syntax EInvoiceSyntax) ([]byte, error) {
	if err := checkAbi(); err != nil {
		return nil, err
	}
	var data *C.uint8_t
	if len(xml) > 0 {
		block := C.CBytes(xml)
		defer C.free(block)
		data = (*C.uint8_t)(block)
	}
	var out *C.uint8_t
	var length C.size_t
	if err := call(func() C.awz_status {
		return C.awz_einvoice_convert_xml(data, C.size_t(len(xml)), C.awz_einvoice_profile(profile), C.awz_einvoice_syntax(syntax), &out, &length)
	}); err != nil {
		return nil, err
	}
	return takeBytes(out, length), nil
}

// ConvertEInvoiceXMLProfile reads an invoice XML and writes it again with a profile of the registry,
// named by its identifier (such as "en16931", "xrechnung", "peppol" or "ro-cius"; "" for the profile
// the XML names), and a syntax. A profile without an EInvoiceProfile value, such as RO_CIUS, works
// the same way; EInvoiceProfiles lists the identifiers. profilesJSON adds profiles in the format of
// the registry; "" for the shipped profiles only. It fails with AWZ_ERROR_INVALID_ARGUMENT for an
// unknown profile or a syntax the profile is not defined for, and with AWZ_ERROR_CONFORMANCE when
// the invoice breaks a rule.
func ConvertEInvoiceXMLProfile(xml []byte, profile string, syntax EInvoiceSyntax, profilesJSON string) ([]byte, error) {
	if err := checkAbi(); err != nil {
		return nil, err
	}
	id, err := cString(profile)
	if err != nil {
		return nil, err
	}
	defer C.free(unsafe.Pointer(id))
	profiles, err := cOptional(profilesJSON)
	if err != nil {
		return nil, err
	}
	defer C.free(unsafe.Pointer(profiles))
	var data *C.uint8_t
	if len(xml) > 0 {
		block := C.CBytes(xml)
		defer C.free(block)
		data = (*C.uint8_t)(block)
	}
	var out *C.uint8_t
	var length C.size_t
	if err := call(func() C.awz_status {
		return C.awz_einvoice_convert_xml_profile(data, C.size_t(len(xml)), id, profiles, C.awz_einvoice_syntax(syntax), &out, &length)
	}); err != nil {
		return nil, err
	}
	return takeBytes(out, length), nil
}

// EInvoiceProfiles returns the e-invoice profiles the library ships, as JSON: identifier, base,
// specification identifier (BT-24), syntaxes, PDF form, schema sets, rule packs, code-list overlays
// and key dates.
func EInvoiceProfiles() (string, error) {
	if err := checkAbi(); err != nil {
		return "", err
	}
	var json *C.char
	var length C.size_t
	if err := call(func() C.awz_status {
		return C.awz_einvoice_profiles(&json, &length)
	}); err != nil {
		return "", err
	}
	return takeText(json, length), nil
}

// ReadEInvoiceXML reads an invoice XML (CII, UBL or ebInterface 4.3 to 6.1) into the EN 16931 JSON
// form and checks it. The JSON has syntax, standard, profile, profile_id, guideline_id, edition,
// warnings, valid, violations, rule_packs and invoice, the invoice in the JSON form of .NET. A broken
// rule is no error: valid is then false. profilesJSON adds profiles in the format of the profile
// registry; "" for the shipped profiles only.
func ReadEInvoiceXML(xml []byte, profilesJSON string) (string, error) {
	return einvoiceJSON(xml, profilesJSON, true)
}

// ValidateEInvoiceXML checks an invoice XML against the schema of its syntax and the rules of its
// profile. The report is JSON with the keys of ReadEInvoiceXML without invoice.
func ValidateEInvoiceXML(xml []byte, profilesJSON string) (string, error) {
	return einvoiceJSON(xml, profilesJSON, false)
}

func einvoiceJSON(xml []byte, profilesJSON string, model bool) (string, error) {
	if err := checkAbi(); err != nil {
		return "", err
	}
	var profiles *C.char
	if profilesJSON != "" {
		text, err := cString(profilesJSON)
		if err != nil {
			return "", err
		}
		defer C.free(unsafe.Pointer(text))
		profiles = text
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
		if model {
			return C.awz_einvoice_read_xml(data, C.size_t(len(xml)), profiles, &json, &length)
		}
		return C.awz_einvoice_validate_xml(data, C.size_t(len(xml)), profiles, &json, &length)
	}); err != nil {
		return "", err
	}
	return takeText(json, length), nil
}

// WriteEInvoiceJSON writes the XML of an e-invoice from invoice data in the EN 16931 JSON form
// (number, issueDate, seller, buyer, lines, payment and so on, as InvoiceJson reads it in .NET; the
// result of ReadEInvoiceXML works too) with a profile and a syntax. Name the profile: EInvoiceAuto
// fails with AWZ_ERROR_INVALID_ARGUMENT. It fails with AWZ_ERROR_DATA when a required business term
// is missing or a value has the wrong form, and with AWZ_ERROR_CONFORMANCE when the invoice breaks a
// rule.
func WriteEInvoiceJSON(invoice string, profile EInvoiceProfile, syntax EInvoiceSyntax) ([]byte, error) {
	if err := checkAbi(); err != nil {
		return nil, err
	}
	text, err := cString(invoice)
	if err != nil {
		return nil, err
	}
	defer C.free(unsafe.Pointer(text))
	var out *C.uint8_t
	var length C.size_t
	if err := call(func() C.awz_status {
		return C.awz_einvoice_write_json(text, C.awz_einvoice_profile(profile), C.awz_einvoice_syntax(syntax), &out, &length)
	}); err != nil {
		return nil, err
	}
	return takeBytes(out, length), nil
}

// ValidateEInvoiceJSON checks invoice data in the EN 16931 JSON form against the rules of a profile,
// without writing XML. The report is JSON with profile, edition, valid, violations, rule_packs,
// uncovered_rule_packs and rule_pack_notice. A broken rule is no error: valid is then false.
func ValidateEInvoiceJSON(invoice string, profile EInvoiceProfile) (string, error) {
	if err := checkAbi(); err != nil {
		return "", err
	}
	text, err := cString(invoice)
	if err != nil {
		return "", err
	}
	defer C.free(unsafe.Pointer(text))
	var json *C.char
	var length C.size_t
	if err := call(func() C.awz_status {
		return C.awz_einvoice_validate_json(text, C.awz_einvoice_profile(profile), &json, &length)
	}); err != nil {
		return "", err
	}
	return takeText(json, length), nil
}

// WriteEInvoiceJSONProfile writes the XML of an e-invoice from invoice data in the EN 16931 JSON
// form with a profile of the profile registry, such as "ro-cius" or "cius-fr" (EInvoiceProfiles lists
// them). profilesJSON adds profiles for this call; "" for the shipped ones only. It fails with
// AWZ_ERROR_INVALID_ARGUMENT for an empty or unknown profile or a syntax the profile is not defined
// for, with AWZ_ERROR_DATA when a required business term is missing, and with AWZ_ERROR_CONFORMANCE
// when the invoice breaks a rule.
func WriteEInvoiceJSONProfile(invoice, profileID string, syntax EInvoiceSyntax, profilesJSON string) ([]byte, error) {
	if err := checkAbi(); err != nil {
		return nil, err
	}
	var blocks cBlocks
	defer blocks.free()
	var text, id, profiles *C.char
	if err := blocks.texts([]textField{{invoice, &text}, {profileID, &id}, {profilesJSON, &profiles}}); err != nil {
		return nil, err
	}
	var out *C.uint8_t
	var length C.size_t
	if err := call(func() C.awz_status {
		return C.awz_einvoice_write_json_profile(text, id, profiles, C.awz_einvoice_syntax(syntax), &out, &length)
	}); err != nil {
		return nil, err
	}
	return takeBytes(out, length), nil
}

// ValidateEInvoiceJSONProfile checks invoice data in the EN 16931 JSON form against the rules of a
// profile of the profile registry, with the rule packs the options select, without writing XML.
// The report is JSON with profile, profile_id, edition, valid, violations, rule_packs,
// uncovered_rule_packs and rule_pack_notice. A broken rule is no error: valid is then false.
func ValidateEInvoiceJSONProfile(invoice, profileID, profilesJSON string, rulePacks EInvoiceRulePackOptions) (string, error) {
	if err := checkAbi(); err != nil {
		return "", err
	}
	var blocks cBlocks
	defer blocks.free()
	var text, id, profiles *C.char
	if err := blocks.texts([]textField{{invoice, &text}, {profileID, &id}, {profilesJSON, &profiles}}); err != nil {
		return "", err
	}
	packs, pins, date, release, err := rulePacks.cStrings()
	defer release()
	if err != nil {
		return "", err
	}
	var json *C.char
	var length C.size_t
	if err := call(func() C.awz_status {
		return C.awz_einvoice_validate_json_profile(text, id, profiles, packs, pins, date, &json, &length)
	}); err != nil {
		return "", err
	}
	return takeText(json, length), nil
}

// ReportEInvoiceXML checks an invoice XML and returns the report in English, German or French as
// JSON: report, version, language, title, valid, lossless, syntax, profile, errors, warnings,
// violations, lost_terms and rule_packs. Each violation has the rule, its text in the language, the
// English message and message_localized, the message in the language. language is "en", "de" or
// "fr"; "" for English.
func ReportEInvoiceXML(xml []byte, language string, profilesJSON string) (string, error) {
	if err := checkAbi(); err != nil {
		return "", err
	}
	code, err := cString(language)
	if err != nil {
		return "", err
	}
	defer C.free(unsafe.Pointer(code))
	profiles, err := cOptional(profilesJSON)
	if err != nil {
		return "", err
	}
	defer C.free(unsafe.Pointer(profiles))
	var data *C.uint8_t
	if len(xml) > 0 {
		block := C.CBytes(xml)
		defer C.free(block)
		data = (*C.uint8_t)(block)
	}
	var json *C.char
	var length C.size_t
	if err := call(func() C.awz_status {
		return C.awz_einvoice_report_xml(data, C.size_t(len(xml)), profiles, code, &json, &length)
	}); err != nil {
		return "", err
	}
	return takeText(json, length), nil
}

// ReportEInvoicePDF checks an invoice XML and returns the report in English, German or French as a
// PDF/A file that is also PDF/UA-1, with the content of ReportEInvoiceXML. font is a TrueType or
// OpenType font to set the report in and embed, since PDF/A embeds every font. language is "en",
// "de" or "fr"; "" for English. pdfa is "pdfa-2a", "pdfa-2b", "pdfa-2u", "pdfa-3a", "pdfa-3b" or
// "pdfa-3u"; "" for pdfa-2a. A missing font fails with AWZ_ERROR_INVALID_ARGUMENT.
func ReportEInvoicePDF(xml []byte, font []byte, language string, pdfa string, profilesJSON string) ([]byte, error) {
	if err := checkAbi(); err != nil {
		return nil, err
	}
	code, err := cString(language)
	if err != nil {
		return nil, err
	}
	defer C.free(unsafe.Pointer(code))
	level, err := cString(pdfa)
	if err != nil {
		return nil, err
	}
	defer C.free(unsafe.Pointer(level))
	profiles, err := cOptional(profilesJSON)
	if err != nil {
		return nil, err
	}
	defer C.free(unsafe.Pointer(profiles))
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
		return C.awz_einvoice_report_pdf(data, C.size_t(len(xml)), profiles, code, face, C.size_t(len(font)), level, &pdf, &length)
	}); err != nil {
		return nil, err
	}
	return takeBytes(pdf, length), nil
}

// EInvoiceConversionReport is the XML a conversion wrote and its report as JSON, with the terms the
// target could not carry in lost_terms.
type EInvoiceConversionReport struct {
	XML    []byte
	Report string
}

// ConvertEInvoiceXMLReport reads an invoice XML, writes it again in a profile of the registry (such
// as "basic-wl" or "xrechnung"; "" for the profile the XML names) and a syntax, and returns the XML
// with the conversion report in a language. With failOnLoss, a conversion that would lose terms
// fails with AWZ_ERROR_CONFORMANCE instead.
func ConvertEInvoiceXMLReport(xml []byte, profile string, syntax EInvoiceSyntax, language string, failOnLoss bool, profilesJSON string) (EInvoiceConversionReport, error) {
	if err := checkAbi(); err != nil {
		return EInvoiceConversionReport{}, err
	}
	id, err := cString(profile)
	if err != nil {
		return EInvoiceConversionReport{}, err
	}
	defer C.free(unsafe.Pointer(id))
	code, err := cString(language)
	if err != nil {
		return EInvoiceConversionReport{}, err
	}
	defer C.free(unsafe.Pointer(code))
	profiles, err := cOptional(profilesJSON)
	if err != nil {
		return EInvoiceConversionReport{}, err
	}
	defer C.free(unsafe.Pointer(profiles))
	var data *C.uint8_t
	if len(xml) > 0 {
		block := C.CBytes(xml)
		defer C.free(block)
		data = (*C.uint8_t)(block)
	}
	fail := C.int32_t(0)
	if failOnLoss {
		fail = 1
	}
	var out *C.uint8_t
	var outLength C.size_t
	var json *C.char
	var jsonLength C.size_t
	if err := call(func() C.awz_status {
		return C.awz_einvoice_convert_xml_report(data, C.size_t(len(xml)), id, profiles, C.awz_einvoice_syntax(syntax), code, fail, &out, &outLength, &json, &jsonLength)
	}); err != nil {
		return EInvoiceConversionReport{}, err
	}
	return EInvoiceConversionReport{XML: takeBytes(out, outLength), Report: takeText(json, jsonLength)}, nil
}

// EInvoiceRulePackOptions selects the rule packs of an e-invoice check. The zero value takes the
// shipped packs in force on the issue date (BT-2) of the invoice.
type EInvoiceRulePackOptions struct {
	// RulePacksJSON adds rule packs in the format of EInvoiceRulePacks; "" for the shipped packs only.
	RulePacksJSON string
	// Pins pins packs as family=pack items, comma-separated, such as "peppol=3.0.21"; "" for none.
	Pins string
	// Date selects the packs for a day in the form yyyy-MM-dd; "" for the issue date of the invoice.
	Date string
}

// cStrings passes the options to C; the caller calls release, also when err is set.
func (o EInvoiceRulePackOptions) cStrings() (*C.char, *C.char, *C.char, func(), error) {
	var packs, pins, date *C.char
	release := func() {
		C.free(unsafe.Pointer(packs))
		C.free(unsafe.Pointer(pins))
		C.free(unsafe.Pointer(date))
	}
	var err error
	if packs, err = cOptional(o.RulePacksJSON); err != nil {
		return nil, nil, nil, release, err
	}
	if pins, err = cOptional(o.Pins); err != nil {
		return nil, nil, nil, release, err
	}
	if date, err = cOptional(o.Date); err != nil {
		return nil, nil, nil, release, err
	}
	return packs, pins, date, release, nil
}

// EInvoiceRulePacks returns the e-invoice rule packs the library ships, as JSON: identifier, family,
// version, upstream publication date, the date each applies from, code lists and rule settings.
// EInvoiceRulePackOptions.RulePacksJSON reads the same format.
func EInvoiceRulePacks() (string, error) {
	if err := checkAbi(); err != nil {
		return "", err
	}
	var json *C.char
	var length C.size_t
	if err := call(func() C.awz_status {
		return C.awz_einvoice_rule_packs(&json, &length)
	}); err != nil {
		return "", err
	}
	return takeText(json, length), nil
}

// ValidateEInvoiceXMLRulePacks checks an invoice XML as ValidateEInvoiceXML does, with the rule packs
// the options select. rule_packs in the JSON names the packs used.
func ValidateEInvoiceXMLRulePacks(xml []byte, profilesJSON string, rulePacks EInvoiceRulePackOptions) (string, error) {
	if err := checkAbi(); err != nil {
		return "", err
	}
	profiles, err := cOptional(profilesJSON)
	if err != nil {
		return "", err
	}
	defer C.free(unsafe.Pointer(profiles))
	packs, pins, date, release, err := rulePacks.cStrings()
	defer release()
	if err != nil {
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
		return C.awz_einvoice_validate_xml_rule_packs(data, C.size_t(len(xml)), profiles, packs, pins, date, &json, &length)
	}); err != nil {
		return "", err
	}
	return takeText(json, length), nil
}

// ReportEInvoiceXMLRulePacks checks an invoice XML and returns the report as ReportEInvoiceXML does,
// with the rule packs the options select. rule_packs in the report names the packs used.
func ReportEInvoiceXMLRulePacks(xml []byte, language string, profilesJSON string, rulePacks EInvoiceRulePackOptions) (string, error) {
	if err := checkAbi(); err != nil {
		return "", err
	}
	code, err := cOptional(language)
	if err != nil {
		return "", err
	}
	defer C.free(unsafe.Pointer(code))
	profiles, err := cOptional(profilesJSON)
	if err != nil {
		return "", err
	}
	defer C.free(unsafe.Pointer(profiles))
	packs, pins, date, release, err := rulePacks.cStrings()
	defer release()
	if err != nil {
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
		return C.awz_einvoice_report_xml_rule_packs(data, C.size_t(len(xml)), profiles, packs, pins, date, code, &json, &length)
	}); err != nil {
		return "", err
	}
	return takeText(json, length), nil
}

// ConvertEInvoiceXMLReportRulePacks converts an invoice XML as ConvertEInvoiceXMLReport does, and
// checks it with the rule packs the options select.
func ConvertEInvoiceXMLReportRulePacks(xml []byte, profile string, syntax EInvoiceSyntax, language string, failOnLoss bool, profilesJSON string, rulePacks EInvoiceRulePackOptions) (EInvoiceConversionReport, error) {
	if err := checkAbi(); err != nil {
		return EInvoiceConversionReport{}, err
	}
	id, err := cOptional(profile)
	if err != nil {
		return EInvoiceConversionReport{}, err
	}
	defer C.free(unsafe.Pointer(id))
	code, err := cOptional(language)
	if err != nil {
		return EInvoiceConversionReport{}, err
	}
	defer C.free(unsafe.Pointer(code))
	profiles, err := cOptional(profilesJSON)
	if err != nil {
		return EInvoiceConversionReport{}, err
	}
	defer C.free(unsafe.Pointer(profiles))
	packs, pins, date, release, err := rulePacks.cStrings()
	defer release()
	if err != nil {
		return EInvoiceConversionReport{}, err
	}
	var data *C.uint8_t
	if len(xml) > 0 {
		block := C.CBytes(xml)
		defer C.free(block)
		data = (*C.uint8_t)(block)
	}
	fail := C.int32_t(0)
	if failOnLoss {
		fail = 1
	}
	var out *C.uint8_t
	var outLength C.size_t
	var json *C.char
	var jsonLength C.size_t
	if err := call(func() C.awz_status {
		return C.awz_einvoice_convert_xml_report_rule_packs(data, C.size_t(len(xml)), id, profiles, packs, pins, date, C.awz_einvoice_syntax(syntax), code, fail, &out, &outLength, &json, &jsonLength)
	}); err != nil {
		return EInvoiceConversionReport{}, err
	}
	return EInvoiceConversionReport{XML: takeBytes(out, outLength), Report: takeText(json, jsonLength)}, nil
}
