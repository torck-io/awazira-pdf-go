// Package awazirapdf calls Awazira.PDF from Go through cgo.
//
// Build with the publish output of Awazira.Pdf.Native, which holds the library and awazira_pdf.h:
//
//	CGO_CFLAGS=-I$DIR CGO_LDFLAGS=-L$DIR go build
//
// Template and Document hold native handles: call Close when you are done. Every failed call
// returns an *Error with the status and the message of the library.
package awazirapdf

/*
#cgo LDFLAGS: -lawazira_pdf
#include <stdlib.h>
#include "awazira_pdf.h"

// Handles are small numbers from a table, not pointers. The Go runtime stops the program when it
// finds a small number in a pointer variable on a stack, so Go keeps handles as uintptr_t, and
// these functions convert them on the C side.
static awz_status go_template_parse(const char *axt, uintptr_t *out) { return awz_template_parse(axt, (awz_template **)out); }
static void go_template_free(uintptr_t t) { awz_template_free((awz_template *)t); }
static awz_status go_template_render(uintptr_t t, const char *json, const char *culture, uint8_t **pdf, size_t *length) { return awz_template_render((awz_template *)t, json, culture, pdf, length); }
static awz_status go_template_render_document(uintptr_t t, const char *json, const char *culture, uintptr_t *out) { return awz_template_render_document((awz_template *)t, json, culture, (awz_document **)out); }
static awz_status go_render(const char *axt, const char *json, const char *culture, uint8_t **pdf, size_t *length) { return awz_render(axt, json, culture, pdf, length); }
static awz_status go_document_open(const uint8_t *data, size_t length, uintptr_t *out) { return awz_document_open(data, length, (awz_document **)out); }
static awz_status go_document_open_file(const char *path, uintptr_t *out) { return awz_document_open_file(path, (awz_document **)out); }
static void go_document_free(uintptr_t d) { awz_document_free((awz_document *)d); }
static awz_status go_document_page_count(uintptr_t d, int32_t *count) { return awz_document_page_count((awz_document *)d, count); }
static awz_status go_document_extract_text(uintptr_t d, int32_t page, char **text, size_t *length) { return awz_document_extract_text((awz_document *)d, page, text, length); }
static awz_status go_document_form_fields(uintptr_t d, char **json, size_t *length) { return awz_document_form_fields((awz_document *)d, json, length); }
static awz_status go_document_add_text_field(uintptr_t d, const char *name, int32_t page, double l, double b, double r, double t) { return awz_document_add_text_field((awz_document *)d, name, page, l, b, r, t); }
static awz_status go_document_add_check_box(uintptr_t d, const char *name, int32_t page, double l, double b, double r, double t) { return awz_document_add_check_box((awz_document *)d, name, page, l, b, r, t); }
static awz_status go_document_set_field(uintptr_t d, const char *name, const char *value) { return awz_document_set_field((awz_document *)d, name, value); }
static awz_status go_document_fill_form(uintptr_t d, const char *json, int32_t *filled, int32_t *unknown) { return awz_document_fill_form((awz_document *)d, json, filled, unknown); }
static awz_status go_document_flatten_form(uintptr_t d, int32_t *flattened) { return awz_document_flatten_form((awz_document *)d, flattened); }
static awz_status go_document_save(uintptr_t d, uint8_t **pdf, size_t *length) { return awz_document_save((awz_document *)d, pdf, length); }
static awz_status go_document_save_file(uintptr_t d, const char *path) { return awz_document_save_file((awz_document *)d, path); }
*/
import "C"

import (
	"errors"
	"fmt"
	"math"
	"runtime"
	"strings"
	"sync"
	"unsafe"
)

// ErrClosed is returned by calls on a closed Template or Document.
var ErrClosed = errors.New("awazirapdf: the handle is closed")

// Error is a failed library call.
type Error struct {
	Status  int    // the number of the status
	Name    string // the name of the status, such as AWZ_ERROR_TEMPLATE
	Message string // the text of the library
	// Code is the error code of the browser package, such as "template" or "invalid-pdf", for an
	// error of BridgeCall; "" for other calls.
	Code string
	// Details is the error of BridgeCall as JSON, {"code":"…","message":"…","diagnostics":[…]};
	// "" for other calls.
	Details string
}

func (e *Error) Error() string { return e.Name + ": " + e.Message }

// call runs one library call and reads the last error on the same operating system thread,
// because each thread has its own last error.
func call(native func() C.awz_status) error {
	runtime.LockOSThread()
	defer runtime.UnlockOSThread()
	status := native()
	if status == C.AWZ_OK {
		return nil
	}
	return &Error{
		Status:  int(status),
		Name:    C.GoString(C.awz_status_name(status)),
		Message: C.GoString(C.awz_last_error_message()),
	}
}

func checkAbi() error {
	if loaded := uint32(C.awz_abi_version()); loaded != uint32(C.AWZ_ABI_VERSION) {
		return fmt.Errorf("awazirapdf: awazira_pdf.h has ABI %d, the library has ABI %d", uint32(C.AWZ_ABI_VERSION), loaded)
	}
	return nil
}

// Version returns the version of the loaded library, such as 1.2.0.
func Version() (string, error) {
	if err := checkAbi(); err != nil {
		return "", err
	}
	return C.GoString(C.awz_version()), nil
}

func invalidArgument(message string) error {
	status := C.awz_status(C.AWZ_ERROR_INVALID_ARGUMENT)
	return &Error{Status: int(status), Name: C.GoString(C.awz_status_name(status)), Message: message}
}

// cString copies a text for a call. C would cut the text at a NUL byte, so that is refused.
func cString(text string) (*C.char, error) {
	if strings.IndexByte(text, 0) >= 0 {
		return nil, invalidArgument("the text contains a NUL byte")
	}
	return C.CString(text), nil
}

// cOptional is cString, with NULL for an empty text.
func cOptional(text string) (*C.char, error) {
	if text == "" {
		return nil, nil
	}
	return cString(text)
}

// pageIndex checks a page index. A conversion to int32 would keep only the low 32 bits.
func pageIndex(page int) (C.int32_t, error) {
	if int64(page) < math.MinInt32 || int64(page) > math.MaxInt32 {
		return 0, invalidArgument(fmt.Sprintf("page %d is out of range", page))
	}
	return C.int32_t(page), nil
}

func free(text *C.char) { C.free(unsafe.Pointer(text)) }

func takeBytes(block *C.uint8_t, length C.size_t) []byte {
	defer C.awz_free(unsafe.Pointer(block))
	return C.GoBytes(unsafe.Pointer(block), C.int(length))
}

func takeText(block *C.char, length C.size_t) string {
	defer C.awz_free(unsafe.Pointer(block))
	return C.GoStringN(block, C.int(length))
}

// Template is a compiled AXT template. Render it as often as needed, with different data. It is
// safe for use by several goroutines.
type Template struct {
	lock   sync.RWMutex
	handle C.uintptr_t
}

// ParseTemplate parses and checks a template. It reads includes, images and style sheets from files
// under the working directory; use ParseTemplateWith to change that.
func ParseTemplate(axt string) (*Template, error) {
	if err := checkAbi(); err != nil {
		return nil, err
	}
	source, err := cString(axt)
	if err != nil {
		return nil, err
	}
	defer free(source)
	t := &Template{}
	if err := call(func() C.awz_status { return C.go_template_parse(source, &t.handle) }); err != nil {
		return nil, err
	}
	return t, nil
}

// Close frees the template. Closing it twice does nothing.
func (t *Template) Close() error {
	t.lock.Lock()
	defer t.lock.Unlock()
	if t.handle != 0 {
		C.go_template_free(t.handle)
		t.handle = 0
	}
	return nil
}

// Render renders the template into PDF bytes. The same input always gives the same bytes. An
// empty json renders without data; an empty culture uses the lang of the template.
func (t *Template) Render(json, culture string) ([]byte, error) {
	t.lock.RLock()
	defer t.lock.RUnlock()
	if t.handle == 0 {
		return nil, ErrClosed
	}
	data, err := cOptional(json)
	if err != nil {
		return nil, err
	}
	defer free(data)
	name, err := cOptional(culture)
	if err != nil {
		return nil, err
	}
	defer free(name)
	var block *C.uint8_t
	var length C.size_t
	if err := call(func() C.awz_status { return C.go_template_render(t.handle, data, name, &block, &length) }); err != nil {
		return nil, err
	}
	return takeBytes(block, length), nil
}

// RenderDocument renders the template into an open document, to change it further before saving.
func (t *Template) RenderDocument(json, culture string) (*Document, error) {
	t.lock.RLock()
	defer t.lock.RUnlock()
	if t.handle == 0 {
		return nil, ErrClosed
	}
	data, err := cOptional(json)
	if err != nil {
		return nil, err
	}
	defer free(data)
	name, err := cOptional(culture)
	if err != nil {
		return nil, err
	}
	defer free(name)
	d := &Document{}
	if err := call(func() C.awz_status { return C.go_template_render_document(t.handle, data, name, &d.handle) }); err != nil {
		return nil, err
	}
	return d, nil
}

// Render parses a template and renders it with JSON data in one call. It gives the same bytes as
// ParseTemplate followed by Template.Render. For many documents from one template, parse it once
// with ParseTemplate instead. An empty json renders without data; an empty culture uses the lang of
// the template. The template reads files under the working directory; use RenderWith to change
// that.
func Render(axt, json, culture string) ([]byte, error) {
	if err := checkAbi(); err != nil {
		return nil, err
	}
	source, err := cString(axt)
	if err != nil {
		return nil, err
	}
	defer free(source)
	data, err := cOptional(json)
	if err != nil {
		return nil, err
	}
	defer free(data)
	name, err := cOptional(culture)
	if err != nil {
		return nil, err
	}
	defer free(name)
	var block *C.uint8_t
	var length C.size_t
	if err := call(func() C.awz_status { return C.go_render(source, data, name, &block, &length) }); err != nil {
		return nil, err
	}
	return takeBytes(block, length), nil
}

// Rect is the rectangle of a form field, in points from the bottom left of the page.
type Rect struct {
	Left, Bottom, Right, Top float64
}

// Document is an open PDF document. It is safe for use by several goroutines.
type Document struct {
	lock   sync.RWMutex
	handle C.uintptr_t
}

// OpenDocument opens a PDF file from memory. The library copies the bytes. An encrypted file opens
// locked: the calls that read its text, form fields, bookmarks, information, attachments,
// conformance claims, checks, conversions and e-invoice return an *Error with the status
// AWZ_ERROR_ENCRYPTION. Open it with OpenDocumentWith and its password.
func OpenDocument(pdf []byte) (*Document, error) {
	if err := checkAbi(); err != nil {
		return nil, err
	}
	d := &Document{}
	var data *C.uint8_t
	if len(pdf) > 0 {
		data = (*C.uint8_t)(unsafe.Pointer(&pdf[0]))
	}
	if err := call(func() C.awz_status { return C.go_document_open(data, C.size_t(len(pdf)), &d.handle) }); err != nil {
		return nil, err
	}
	runtime.KeepAlive(pdf)
	return d, nil
}

// OpenDocumentFile opens a PDF file from disk. The file is read at once and not kept open.
func OpenDocumentFile(path string) (*Document, error) {
	if err := checkAbi(); err != nil {
		return nil, err
	}
	name, err := cString(path)
	if err != nil {
		return nil, err
	}
	defer free(name)
	d := &Document{}
	if err := call(func() C.awz_status { return C.go_document_open_file(name, &d.handle) }); err != nil {
		return nil, err
	}
	return d, nil
}

// Close closes the document. Closing it twice does nothing.
func (d *Document) Close() error {
	d.lock.Lock()
	defer d.lock.Unlock()
	if d.handle != 0 {
		C.go_document_free(d.handle)
		d.handle = 0
	}
	return nil
}

// with runs a native call while the handle cannot be closed.
func (d *Document) with(native func(handle C.uintptr_t) C.awz_status) error {
	d.lock.RLock()
	defer d.lock.RUnlock()
	if d.handle == 0 {
		return ErrClosed
	}
	return call(func() C.awz_status { return native(d.handle) })
}

// PageCount returns the number of pages.
func (d *Document) PageCount() (int, error) {
	var count C.int32_t
	err := d.with(func(h C.uintptr_t) C.awz_status { return C.go_document_page_count(h, &count) })
	return int(count), err
}

// Text extracts the text of every page, in reading order.
func (d *Document) Text() (string, error) { return d.PageText(-1) }

// PageText extracts the text of one page, counted from zero, or of every page with page = -1.
func (d *Document) PageText(page int) (string, error) {
	index, err := pageIndex(page)
	if err != nil {
		return "", err
	}
	var block *C.char
	var length C.size_t
	if err := d.with(func(h C.uintptr_t) C.awz_status {
		return C.go_document_extract_text(h, index, &block, &length)
	}); err != nil {
		return "", err
	}
	return takeText(block, length), nil
}

// FormFields lists the form fields as a JSON array of name, kind and values objects.
func (d *Document) FormFields() (string, error) {
	var block *C.char
	var length C.size_t
	if err := d.with(func(h C.uintptr_t) C.awz_status { return C.go_document_form_fields(h, &block, &length) }); err != nil {
		return "", err
	}
	return takeText(block, length), nil
}

// AddTextField adds a text field to a page, counted from zero.
func (d *Document) AddTextField(name string, page int, at Rect) error {
	index, err := pageIndex(page)
	if err != nil {
		return err
	}
	field, err := cString(name)
	if err != nil {
		return err
	}
	defer free(field)
	return d.with(func(h C.uintptr_t) C.awz_status {
		return C.go_document_add_text_field(h, field, index, C.double(at.Left), C.double(at.Bottom), C.double(at.Right), C.double(at.Top))
	})
}

// AddCheckBox adds an unchecked check box to a page, counted from zero.
func (d *Document) AddCheckBox(name string, page int, at Rect) error {
	index, err := pageIndex(page)
	if err != nil {
		return err
	}
	field, err := cString(name)
	if err != nil {
		return err
	}
	defer free(field)
	return d.with(func(h C.uintptr_t) C.awz_status {
		return C.go_document_add_check_box(h, field, index, C.double(at.Left), C.double(at.Bottom), C.double(at.Right), C.double(at.Top))
	})
}

// SetField sets one form field.
func (d *Document) SetField(name, value string) error {
	field, err := cString(name)
	if err != nil {
		return err
	}
	defer free(field)
	text, err := cString(value)
	if err != nil {
		return err
	}
	defer free(text)
	return d.with(func(h C.uintptr_t) C.awz_status { return C.go_document_set_field(h, field, text) })
}

// ClearField clears one form field.
func (d *Document) ClearField(name string) error {
	field, err := cString(name)
	if err != nil {
		return err
	}
	defer free(field)
	return d.with(func(h C.uintptr_t) C.awz_status { return C.go_document_set_field(h, field, nil) })
}

// FillForm fills fields from a JSON object. It returns the numbers of filled and unknown fields.
func (d *Document) FillForm(json string) (filled, unknown int, err error) {
	data, err := cString(json)
	if err != nil {
		return 0, 0, err
	}
	defer free(data)
	var f, u C.int32_t
	err = d.with(func(h C.uintptr_t) C.awz_status { return C.go_document_fill_form(h, data, &f, &u) })
	return int(f), int(u), err
}

// FlattenForm makes the field values page content and returns the number of fields flattened.
func (d *Document) FlattenForm() (int, error) {
	var flattened C.int32_t
	err := d.with(func(h C.uintptr_t) C.awz_status { return C.go_document_flatten_form(h, &flattened) })
	return int(flattened), err
}

// Save saves the document to memory. It stays open.
func (d *Document) Save() ([]byte, error) {
	var block *C.uint8_t
	var length C.size_t
	if err := d.with(func(h C.uintptr_t) C.awz_status { return C.go_document_save(h, &block, &length) }); err != nil {
		return nil, err
	}
	return takeBytes(block, length), nil
}

// SaveFile saves the document to a file, replacing it. It stays open.
func (d *Document) SaveFile(path string) error {
	name, err := cString(path)
	if err != nil {
		return err
	}
	defer free(name)
	return d.with(func(h C.uintptr_t) C.awz_status { return C.go_document_save_file(h, name) })
}
