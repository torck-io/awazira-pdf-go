package awazirapdf

/*
#include <stdlib.h>
#include "awazira_pdf.h"

// The editing calls, with handles as uintptr_t (see awazirapdf.go).
static awz_status go_document_new(uintptr_t *out) { return awz_document_new((awz_document **)out); }
static awz_status go_document_merge(uintptr_t *handles, int32_t count, uintptr_t *out) { return awz_document_merge((awz_document *const *)handles, count, (awz_document **)out); }
static awz_status go_document_extract_pages(uintptr_t d, int32_t first, int32_t count, uintptr_t *out) { return awz_document_extract_pages((awz_document *)d, first, count, (awz_document **)out); }
static awz_status go_document_insert_pages(uintptr_t d, int32_t index, uintptr_t s, int32_t first, int32_t count) { return awz_document_insert_pages((awz_document *)d, index, (awz_document *)s, first, count); }
static awz_status go_document_insert_blank_page(uintptr_t d, int32_t index, double width, double height) { return awz_document_insert_blank_page((awz_document *)d, index, width, height); }
static awz_status go_document_remove_pages(uintptr_t d, int32_t first, int32_t count) { return awz_document_remove_pages((awz_document *)d, first, count); }
static awz_status go_document_move_page(uintptr_t d, int32_t from, int32_t to) { return awz_document_move_page((awz_document *)d, from, to); }
static awz_status go_document_rotate_page(uintptr_t d, int32_t page, int32_t degrees) { return awz_document_rotate_page((awz_document *)d, page, degrees); }
static awz_status go_document_page_info(uintptr_t d, int32_t page, double *width, double *height, int32_t *rotation) { return awz_document_page_info((awz_document *)d, page, width, height, rotation); }
static awz_status go_document_outline(uintptr_t d, char **json, size_t *length) { return awz_document_outline((awz_document *)d, json, length); }
static awz_status go_document_set_outline(uintptr_t d, const char *json) { return awz_document_set_outline((awz_document *)d, json); }
static awz_status go_document_info(uintptr_t d, char **json, size_t *length) { return awz_document_info((awz_document *)d, json, length); }
static awz_status go_document_set_info(uintptr_t d, const char *json) { return awz_document_set_info((awz_document *)d, json); }
static awz_status go_document_attachments(uintptr_t d, char **json, size_t *length) { return awz_document_attachments((awz_document *)d, json, length); }
static awz_status go_document_add_attachment(uintptr_t d, const char *name, const uint8_t *data, size_t length, const char *mime, const char *description) { return awz_document_add_attachment((awz_document *)d, name, data, length, mime, description); }
static awz_status go_document_attachment_data(uintptr_t d, const char *name, uint8_t **data, size_t *length) { return awz_document_attachment_data((awz_document *)d, name, data, length); }
static awz_status go_document_remove_attachment(uintptr_t d, const char *name) { return awz_document_remove_attachment((awz_document *)d, name); }
static awz_status go_document_stamp(uintptr_t d, int32_t page, const char *text, const awz_stamp_options *options) { return awz_document_stamp((awz_document *)d, page, text, options); }
static awz_status go_document_overlay_page(uintptr_t d, int32_t page, uintptr_t s, int32_t source_page, int32_t behind) { return awz_document_overlay_page((awz_document *)d, page, (awz_document *)s, source_page, behind); }
static awz_status go_document_save_optimized(uintptr_t d, uint8_t **pdf, size_t *length) { return awz_document_save_optimized((awz_document *)d, pdf, length); }
static awz_status go_document_shrink(uintptr_t d, size_t max_bytes, uint8_t **pdf, size_t *length, int32_t *reached) { return awz_document_shrink((awz_document *)d, max_bytes, pdf, length, reached); }
*/
import "C"

import (
	"fmt"
	"math"
	"runtime"
	"sort"
	"unsafe"
)

// StampPosition says where a text stamp sits on the page as a viewer shows it.
type StampPosition int

// The positions of a text stamp. StampCenter, the zero value, is the default.
const (
	StampCenter       StampPosition = C.AWZ_STAMP_CENTER        // the centre of the page
	StampTopLeft      StampPosition = C.AWZ_STAMP_TOP_LEFT      // the top left corner
	StampTopCenter    StampPosition = C.AWZ_STAMP_TOP_CENTER    // centred at the top
	StampTopRight     StampPosition = C.AWZ_STAMP_TOP_RIGHT     // the top right corner
	StampMiddleLeft   StampPosition = C.AWZ_STAMP_MIDDLE_LEFT   // centred at the left edge
	StampMiddleRight  StampPosition = C.AWZ_STAMP_MIDDLE_RIGHT  // centred at the right edge
	StampBottomLeft   StampPosition = C.AWZ_STAMP_BOTTOM_LEFT   // the bottom left corner
	StampBottomCenter StampPosition = C.AWZ_STAMP_BOTTOM_CENTER // centred at the bottom
	StampBottomRight  StampPosition = C.AWZ_STAMP_BOTTOM_RIGHT  // the bottom right corner
)

// StampOptions sets the look and place of a text stamp, such as a watermark. The zero value is 12
// point black Helvetica in the centre, opaque and upright.
type StampOptions struct {
	Position StampPosition // where the stamp sits
	Font     string        // a standard PDF font, such as Helvetica-Bold; empty for Helvetica
	FontSize float64       // the font size in points; 0 for 12
	Color    string        // the colour as #RRGGBB; empty for black
	Opacity  *float64      // from 0 (invisible) to 1 (opaque); nil for 1
	Rotation float64       // the anticlockwise rotation in degrees
	Margins  *[2]float64   // the distances from the left or right edge and from the top or bottom edge; nil for 36 points
	Behind   bool          // under the page content, as a watermark
}

// PageInfo is the size and rotation of a page as a viewer shows it.
type PageInfo struct {
	Width, Height float64 // in points, with the rotation applied
	Rotation      int     // clockwise: 0, 90, 180 or 270
}

// number checks a count or an index. A conversion to int32 would keep only the low 32 bits.
func number(value int, name string) (C.int32_t, error) {
	if int64(value) < math.MinInt32 || int64(value) > math.MaxInt32 {
		return 0, invalidArgument(fmt.Sprintf("%s %d is out of range", name, value))
	}
	return C.int32_t(value), nil
}

// readLock takes the read locks of the documents, each once, in one fixed order: their addresses.
// A pending Close blocks new readers of its document, so two calls that took the same two locks in
// opposite orders could each wait for the other's document for ever. It returns the unlock function.
func readLock(documents ...*Document) func() {
	distinct := make([]*Document, 0, len(documents))
	seen := make(map[*Document]bool, len(documents))
	for _, document := range documents {
		if !seen[document] {
			seen[document] = true
			distinct = append(distinct, document)
		}
	}
	sort.Slice(distinct, func(i, j int) bool {
		return uintptr(unsafe.Pointer(distinct[i])) < uintptr(unsafe.Pointer(distinct[j]))
	})
	for _, document := range distinct {
		document.lock.RLock()
	}
	return func() {
		for i := len(distinct) - 1; i >= 0; i-- {
			distinct[i].lock.RUnlock()
		}
	}
}

// withSource runs a native call while neither document can be closed. The source may be d.
func (d *Document) withSource(source *Document, native func(handle, other C.uintptr_t) C.awz_status) error {
	if source == nil {
		return invalidArgument("the source document is nil")
	}
	unlock := readLock(d, source)
	defer unlock()
	if d.handle == 0 || source.handle == 0 {
		return ErrClosed
	}
	return call(func() C.awz_status { return native(d.handle, source.handle) })
}

func (d *Document) json(native func(handle C.uintptr_t, json **C.char, length *C.size_t) C.awz_status) (string, error) {
	var block *C.char
	var length C.size_t
	if err := d.with(func(h C.uintptr_t) C.awz_status { return native(h, &block, &length) }); err != nil {
		return "", err
	}
	return takeText(block, length), nil
}

func (d *Document) text(value string, native func(handle C.uintptr_t, text *C.char) C.awz_status) error {
	text, err := cString(value)
	if err != nil {
		return err
	}
	defer free(text)
	return d.with(func(h C.uintptr_t) C.awz_status { return native(h, text) })
}

// NewDocument creates an empty document without pages.
func NewDocument() (*Document, error) {
	if err := checkAbi(); err != nil {
		return nil, err
	}
	d := &Document{}
	if err := call(func() C.awz_status { return C.go_document_new(&d.handle) }); err != nil {
		return nil, err
	}
	return d, nil
}

// MergeDocuments creates a new document with every page of the documents, in order. A document may
// appear more than once; the documents are not changed.
func MergeDocuments(documents ...*Document) (*Document, error) {
	if err := checkAbi(); err != nil {
		return nil, err
	}
	count, err := number(len(documents), "count")
	if err != nil {
		return nil, err
	}
	for i, document := range documents {
		if document == nil {
			return nil, invalidArgument(fmt.Sprintf("document %d is nil", i))
		}
	}
	unlock := readLock(documents...)
	defer unlock()
	handles := make([]C.uintptr_t, len(documents)+1)
	for i, document := range documents {
		if document.handle == 0 {
			return nil, ErrClosed
		}
		handles[i] = document.handle
	}
	d := &Document{}
	if err := call(func() C.awz_status { return C.go_document_merge(&handles[0], count, &d.handle) }); err != nil {
		return nil, err
	}
	return d, nil
}

// ExtractPages copies count pages from first, counted from zero, into a new document, for example
// to split this one.
func (d *Document) ExtractPages(first, count int) (*Document, error) {
	from, err := number(first, "first")
	if err != nil {
		return nil, err
	}
	n, err := number(count, "count")
	if err != nil {
		return nil, err
	}
	part := &Document{}
	if err := d.with(func(h C.uintptr_t) C.awz_status { return C.go_document_extract_pages(h, from, n, &part.handle) }); err != nil {
		return nil, err
	}
	return part, nil
}

// InsertPages copies count pages of source, which may be d itself, from first to index, from 0 to
// the page count.
func (d *Document) InsertPages(index int, source *Document, first, count int) error {
	at, err := number(index, "index")
	if err != nil {
		return err
	}
	from, err := number(first, "first")
	if err != nil {
		return err
	}
	n, err := number(count, "count")
	if err != nil {
		return err
	}
	return d.withSource(source, func(h, s C.uintptr_t) C.awz_status { return C.go_document_insert_pages(h, at, s, from, n) })
}

// InsertBlankPage inserts an empty page of width by height points at index.
func (d *Document) InsertBlankPage(index int, width, height float64) error {
	at, err := number(index, "index")
	if err != nil {
		return err
	}
	return d.with(func(h C.uintptr_t) C.awz_status {
		return C.go_document_insert_blank_page(h, at, C.double(width), C.double(height))
	})
}

// RemovePages removes count pages from first, with their fields and annotations.
func (d *Document) RemovePages(first, count int) error {
	from, err := number(first, "first")
	if err != nil {
		return err
	}
	n, err := number(count, "count")
	if err != nil {
		return err
	}
	return d.with(func(h C.uintptr_t) C.awz_status { return C.go_document_remove_pages(h, from, n) })
}

// MovePage moves a page to another position.
func (d *Document) MovePage(from, to int) error {
	a, err := number(from, "from")
	if err != nil {
		return err
	}
	b, err := number(to, "to")
	if err != nil {
		return err
	}
	return d.with(func(h C.uintptr_t) C.awz_status { return C.go_document_move_page(h, a, b) })
}

// RotatePage turns one page, or every page with page = -1, by a multiple of 90 degrees, clockwise
// when positive.
func (d *Document) RotatePage(page, degrees int) error {
	index, err := pageIndex(page)
	if err != nil {
		return err
	}
	angle, err := number(degrees, "degrees")
	if err != nil {
		return err
	}
	return d.with(func(h C.uintptr_t) C.awz_status { return C.go_document_rotate_page(h, index, angle) })
}

// PageInfo returns the size and rotation of a page as a viewer shows it.
func (d *Document) PageInfo(page int) (PageInfo, error) {
	index, err := pageIndex(page)
	if err != nil {
		return PageInfo{}, err
	}
	var width, height C.double
	var rotation C.int32_t
	err = d.with(func(h C.uintptr_t) C.awz_status { return C.go_document_page_info(h, index, &width, &height, &rotation) })
	return PageInfo{Width: float64(width), Height: float64(height), Rotation: int(rotation)}, err
}

// Outline lists the bookmarks as a JSON array of title, page, uri, open, bold, italic and children
// objects.
func (d *Document) Outline() (string, error) {
	return d.json(func(h C.uintptr_t, json **C.char, length *C.size_t) C.awz_status { return C.go_document_outline(h, json, length) })
}

// SetOutline replaces the bookmarks with a JSON array in the shape Outline returns.
func (d *Document) SetOutline(json string) error {
	return d.text(json, func(h C.uintptr_t, text *C.char) C.awz_status { return C.go_document_set_outline(h, text) })
}

// Info returns the document information as a JSON object with title, author, subject, keywords,
// creator, producer, lang, created and modified; the dates are ISO 8601 text.
func (d *Document) Info() (string, error) {
	return d.json(func(h C.uintptr_t, json **C.char, length *C.size_t) C.awz_status { return C.go_document_info(h, json, length) })
}

// SetInfo changes the document information from a JSON object. A string sets a value; null removes
// it; a key that is left out keeps its value.
func (d *Document) SetInfo(json string) error {
	return d.text(json, func(h C.uintptr_t, text *C.char) C.awz_status { return C.go_document_set_info(h, text) })
}

// Attachments lists the attachments as a JSON array of name, mime_type, size and description
// objects.
func (d *Document) Attachments() (string, error) {
	return d.json(func(h C.uintptr_t, json **C.char, length *C.size_t) C.awz_status { return C.go_document_attachments(h, json, length) })
}

// AddAttachment embeds a file. An empty mimeType lets the library guess it from the name; an empty
// description stores none.
func (d *Document) AddAttachment(name string, content []byte, mimeType, description string) error {
	file, err := cString(name)
	if err != nil {
		return err
	}
	defer free(file)
	mime, err := cOptional(mimeType)
	if err != nil {
		return err
	}
	defer free(mime)
	about, err := cOptional(description)
	if err != nil {
		return err
	}
	defer free(about)
	var data *C.uint8_t
	if len(content) > 0 {
		data = (*C.uint8_t)(unsafe.Pointer(&content[0]))
	}
	err = d.with(func(h C.uintptr_t) C.awz_status {
		return C.go_document_add_attachment(h, file, data, C.size_t(len(content)), mime, about)
	})
	runtime.KeepAlive(content)
	return err
}

// AttachmentData returns the bytes of an attachment.
func (d *Document) AttachmentData(name string) ([]byte, error) {
	file, err := cString(name)
	if err != nil {
		return nil, err
	}
	defer free(file)
	var block *C.uint8_t
	var length C.size_t
	if err := d.with(func(h C.uintptr_t) C.awz_status { return C.go_document_attachment_data(h, file, &block, &length) }); err != nil {
		return nil, err
	}
	return takeBytes(block, length), nil
}

// RemoveAttachment removes an attachment.
func (d *Document) RemoveAttachment(name string) error {
	return d.text(name, func(h C.uintptr_t, text *C.char) C.awz_status { return C.go_document_remove_attachment(h, text) })
}

// Stamp places a line of text on one page, or on every page with page = -1: a watermark or a label.
func (d *Document) Stamp(page int, text string, options StampOptions) error {
	index, err := pageIndex(page)
	if err != nil {
		return err
	}
	value, err := cString(text)
	if err != nil {
		return err
	}
	defer free(value)
	native, release, err := stampOptions(options)
	if err != nil {
		return err
	}
	defer release()
	return d.with(func(h C.uintptr_t) C.awz_status { return C.go_document_stamp(h, index, value, &native) })
}

// OverlayPage draws a page of source, which may be d itself, over one page, or every page with
// page = -1; under the page content when behind is true.
func (d *Document) OverlayPage(page int, source *Document, sourcePage int, behind bool) error {
	index, err := pageIndex(page)
	if err != nil {
		return err
	}
	from, err := number(sourcePage, "sourcePage")
	if err != nil {
		return err
	}
	under := C.int32_t(0)
	if behind {
		under = 1
	}
	return d.withSource(source, func(h, s C.uintptr_t) C.awz_status { return C.go_document_overlay_page(h, index, s, from, under) })
}

// SaveOptimized saves the document to memory as a small file, without any loss. It stays open.
func (d *Document) SaveOptimized() ([]byte, error) {
	var block *C.uint8_t
	var length C.size_t
	if err := d.with(func(h C.uintptr_t) C.awz_status { return C.go_document_save_optimized(h, &block, &length) }); err != nil {
		return nil, err
	}
	return takeBytes(block, length), nil
}

// Shrink saves the document as small as needed to fit maxBytes, if the library can: first without
// loss, then with images stored with fewer pixels. It returns the smallest file and whether it fits.
func (d *Document) Shrink(maxBytes int) ([]byte, bool, error) {
	if maxBytes < 0 {
		return nil, false, invalidArgument(fmt.Sprintf("maxBytes %d is negative", maxBytes))
	}
	var block *C.uint8_t
	var length C.size_t
	var reached C.int32_t
	if err := d.with(func(h C.uintptr_t) C.awz_status {
		return C.go_document_shrink(h, C.size_t(maxBytes), &block, &length, &reached)
	}); err != nil {
		return nil, false, err
	}
	return takeBytes(block, length), reached != 0, nil
}
