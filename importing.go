package awazirapdf

/*
#include <stdlib.h>
#include "awazira_pdf.h"

// Import options, reorder, split by bookmarks, font stamps, attachment presets, portfolios and
// shrink options, with handles as uintptr_t (see awazirapdf.go).
static awz_status go_document_merge_with(uintptr_t *handles, int32_t count, const awz_import_options *options, uintptr_t *out, char **report, size_t *length) { return awz_document_merge_with((awz_document *const *)handles, count, options, (awz_document **)out, report, length); }
static awz_status go_document_extract_pages_with(uintptr_t d, int32_t first, int32_t count, const awz_import_options *options, uintptr_t *out) { return awz_document_extract_pages_with((awz_document *)d, first, count, options, (awz_document **)out); }
static awz_status go_document_insert_pages_with(uintptr_t d, int32_t index, uintptr_t s, int32_t first, int32_t count, const awz_import_options *options, char **report, size_t *length) { return awz_document_insert_pages_with((awz_document *)d, index, (awz_document *)s, first, count, options, report, length); }
static awz_status go_document_reorder_pages(uintptr_t d, const int32_t *order, int32_t count) { return awz_document_reorder_pages((awz_document *)d, order, count); }
static awz_status go_document_outline_parts(uintptr_t d, int32_t level, char **json, size_t *length) { return awz_document_outline_parts((awz_document *)d, level, json, length); }
static awz_status go_document_stamp_with_font(uintptr_t d, int32_t page, const char *text, const uint8_t *font, size_t length, const awz_stamp_options *options) { return awz_document_stamp_with_font((awz_document *)d, page, text, font, length, options); }
static awz_status go_document_add_attachment_with(uintptr_t d, const char *name, const uint8_t *data, size_t length, const awz_attachment_options *options) { return awz_document_add_attachment_with((awz_document *)d, name, data, length, options); }
static awz_status go_document_portfolio(uintptr_t d, char **json, size_t *length) { return awz_document_portfolio((awz_document *)d, json, length); }
static awz_status go_document_set_portfolio(uintptr_t d, const char *json) { return awz_document_set_portfolio((awz_document *)d, json); }
static awz_status go_document_shrink_with(uintptr_t d, size_t max_bytes, const awz_shrink_options *options, uint8_t **pdf, size_t *length, int32_t *reached, double *scale) { return awz_document_shrink_with((awz_document *)d, max_bytes, options, pdf, length, reached, scale); }
*/
import "C"

import (
	"fmt"
	"runtime"
	"unsafe"
)

// FieldConflict says what happens when a copied form field has the name of a field the target
// already has.
type FieldConflict int

// The answers to a form field name that is used twice. FieldRename, the zero value, is the default.
const (
	FieldRename FieldConflict = C.AWZ_FIELD_CONFLICT_RENAME // the copied field gets a new name, such as name_2
	FieldMerge  FieldConflict = C.AWZ_FIELD_CONFLICT_MERGE  // the copied field joins the existing field
	FieldDrop   FieldConflict = C.AWZ_FIELD_CONFLICT_DROP   // the copied field is left out
	FieldFail   FieldConflict = C.AWZ_FIELD_CONFLICT_FAIL   // the call fails and nothing is copied
)

// LinkPolicy says what happens to links whose target page is not copied.
type LinkPolicy int

// The link policies. LinksKeepWhereTargetCopied, the zero value, is the default.
const (
	LinksKeepWhereTargetCopied LinkPolicy = C.AWZ_LINKS_KEEP_WHERE_TARGET_COPIED // links to copied pages keep working; others are removed
	LinksDropPageLinks         LinkPolicy = C.AWZ_LINKS_DROP_PAGE_LINKS          // every link to a page is removed; web links stay
)

// LayerPolicy says what happens to the layers (optional content groups) of copied pages.
type LayerPolicy int

// The layer policies. LayersMergeByName, the zero value, is the default.
const (
	LayersMergeByName  LayerPolicy = C.AWZ_LAYERS_MERGE_BY_NAME // a layer joins the layer of the target with the same name
	LayersKeepSeparate LayerPolicy = C.AWZ_LAYERS_KEEP_SEPARATE // every copied layer stays a layer of its own
)

// StructurePolicy says what happens to the tags (the structure tree) of copied pages.
type StructurePolicy int

// The structure policies. StructureCopy, the zero value, is the default.
const (
	StructureCopy StructurePolicy = C.AWZ_STRUCTURE_COPY // the tags are copied
	StructureDrop StructurePolicy = C.AWZ_STRUCTURE_DROP // the tags are left out
)

// AttachmentMerge says what happens to document-level attachments whose name the target already has.
type AttachmentMerge int

// The attachment policies. AttachmentsRenameDuplicates, the zero value, is the default.
const (
	AttachmentsRenameDuplicates AttachmentMerge = C.AWZ_ATTACHMENTS_RENAME_DUPLICATES // the copied file gets a new name
	AttachmentsKeepExisting     AttachmentMerge = C.AWZ_ATTACHMENTS_KEEP_EXISTING     // the file of the target stays
	AttachmentsReplaceExisting  AttachmentMerge = C.AWZ_ATTACHMENTS_REPLACE_EXISTING  // the copy replaces the file of the target
	AttachmentsDrop             AttachmentMerge = C.AWZ_ATTACHMENTS_DROP              // no attachments are copied
)

// ImportOptions sets how pages are copied from another document. The zero value keeps the
// defaults of PdfImportOptions in .NET.
type ImportOptions struct {
	FormFields            FieldConflict   // what happens when a form field name is used twice
	Links                 LinkPolicy      // what happens to links to pages that are not copied
	Layers                LayerPolicy     // what happens to layers
	Structure             StructurePolicy // what happens to the tags
	Attachments           AttachmentMerge // what happens to document-level attachments with a name the target has
	DropAnnotations       bool            // leaves out the annotations of the copied pages, such as comments and links
	SeparateResources     bool            // copies the fonts and images of each page on their own
	DropBookmarks         bool            // leaves out the bookmarks of the copied pages
	DropNamedDestinations bool            // leaves out the named destinations of the copied pages
}

// AttachmentPreset gives the file name, the MIME type, the relationship and the rules of a kind of file.
type AttachmentPreset int

// The presets. PresetNone, the zero value, is a plain file.
const (
	PresetNone           AttachmentPreset = C.AWZ_ATTACHMENT_PRESET_NONE            // a plain file
	PresetOriginalEmail  AttachmentPreset = C.AWZ_ATTACHMENT_PRESET_ORIGINAL_EMAIL  // an archived e-mail, original.eml unless named
	PresetSourceData     AttachmentPreset = C.AWZ_ATTACHMENT_PRESET_SOURCE_DATA     // the data behind the document; it needs a name
	PresetSignedEvidence AttachmentPreset = C.AWZ_ATTACHMENT_PRESET_SIGNED_EVIDENCE // evidence that supports the document; it needs a name
	PresetEInvoice       AttachmentPreset = C.AWZ_ATTACHMENT_PRESET_EINVOICE        // the CII XML of an e-invoice; set EInvoiceProfile too
)

// Relationship says how an embedded file relates to the content it belongs to (the
// /AFRelationship of PDF/A-3).
type Relationship int

// The relationships. RelationshipUnspecified, the zero value, also means "not set".
const (
	RelationshipUnspecified      Relationship = C.AWZ_RELATIONSHIP_UNSPECIFIED       // unspecified
	RelationshipSource           Relationship = C.AWZ_RELATIONSHIP_SOURCE            // the original content the PDF was made from
	RelationshipData             Relationship = C.AWZ_RELATIONSHIP_DATA              // data the visible content is derived from
	RelationshipAlternative      Relationship = C.AWZ_RELATIONSHIP_ALTERNATIVE       // another form of the content, such as e-invoice XML
	RelationshipSupplement       Relationship = C.AWZ_RELATIONSHIP_SUPPLEMENT        // a supplement, such as a signed evidence file
	RelationshipEncryptedPayload Relationship = C.AWZ_RELATIONSHIP_ENCRYPTED_PAYLOAD // an encrypted payload document (PDF 2.0)
	RelationshipFormData         Relationship = C.AWZ_RELATIONSHIP_FORM_DATA         // the data of a form, such as XFDF
	RelationshipSchema           Relationship = C.AWZ_RELATIONSHIP_SCHEMA            // a schema for the content, such as an XSD
)

// AttachmentIcon is the icon of a file attachment on a page.
type AttachmentIcon int

// The icons. IconPushPin, the zero value, is the default.
const (
	IconPushPin   AttachmentIcon = C.AWZ_ATTACHMENT_ICON_PUSH_PIN  // a push pin
	IconPaperclip AttachmentIcon = C.AWZ_ATTACHMENT_ICON_PAPERCLIP // a paperclip
	IconGraph     AttachmentIcon = C.AWZ_ATTACHMENT_ICON_GRAPH     // a small chart
	IconTag       AttachmentIcon = C.AWZ_ATTACHMENT_ICON_TAG       // a tag
)

// AttachmentIconPlace says where the icon of a file attachment sits on its page, in points from
// the bottom-left corner. Viewers draw icons about 16 by 20 points.
type AttachmentIconPlace struct {
	X, Y          float64        // the bottom-left corner
	Width, Height float64        // the size
	Icon          AttachmentIcon // the icon
}

// AttachmentOptions sets where an embedded file goes and what kind of file it is. Without a page
// the file is a document-level attachment; with a page it belongs to that page, and with an icon
// it shows on it.
type AttachmentOptions struct {
	Preset          AttachmentPreset     // the preset; PresetNone for a plain file
	EInvoiceProfile EInvoiceProfile      // the profile of PresetEInvoice, from EInvoiceMinimum to EInvoiceXRechnung
	Relationship    Relationship         // the relationship of a file without a preset
	MimeType        string               // the MIME type; empty for the preset's type or a guess from the name
	Description     string               // the description viewers show
	Folder          string               // the portfolio folder of a document-level file, such as 2026/October
	Page            *int                 // the zero-based page the file belongs to; nil for a document-level file
	Icon            *AttachmentIconPlace // where the file shows as an icon on its page; nil for an associated file of the page
}

// ShrinkOptions sets how ShrinkWith stores images with fewer pixels. The zero value keeps the defaults.
type ShrinkOptions struct {
	Scales        []float64 // the image scales to try, in order; nil for 0.75, 0.5, 0.35 and 0.25
	MinimumPixels int       // the smallest width or height in pixels an image keeps; 0 for 32
	JpegQualities []int     // the JPEG qualities to try for photos, best first, each from 1 to 100; nil for 80 and 60
	Lossless      bool      // stores every image losslessly; leave JpegQualities nil

	// Optimize holds the steps of OptimizeWith that run first, before the search for the size;
	// nil for the lossless save alone.
	Optimize *OptimizeOptions
}

// ShrunkFile is what ShrinkWith made.
type ShrunkFile struct {
	PDF         []byte  // the smallest file the library made
	Reached     bool    // whether it fits the size asked for
	Scale       float64 // the image scale the file uses; 1 when the images keep their pixels
	JpegQuality int     // the JPEG quality photos were stored with; 0 when no image was stored as JPEG

	// OptimizeReport is the report of the optimize steps as JSON, as OptimizedFile.Report; empty
	// without ShrinkOptions.Optimize.
	OptimizeReport string
}

// native fills an awz_import_options struct. A Go value starts with every byte zero, padding too.
func (o ImportOptions) native() C.awz_import_options {
	var native C.awz_import_options
	native.size = C.size_t(unsafe.Sizeof(native))
	native.form_fields = C.awz_field_conflict(o.FormFields)
	native.links = C.awz_link_policy(o.Links)
	native.layers = C.awz_layer_policy(o.Layers)
	native.structure = C.awz_structure_policy(o.Structure)
	native.attachments = C.awz_attachment_merge(o.Attachments)
	native.drop_annotations = cFlag(o.DropAnnotations)
	native.separate_resources = cFlag(o.SeparateResources)
	native.drop_bookmarks = cFlag(o.DropBookmarks)
	native.drop_named_destinations = cFlag(o.DropNamedDestinations)
	return native
}

func cFlag(value bool) C.int32_t {
	if value {
		return 1
	}
	return 0
}

// MergeDocumentsWith merges documents with import options. It returns the new document and the
// import report as JSON, which says what the copy changed. A document may appear more than once;
// the documents are not changed.
func MergeDocumentsWith(options ImportOptions, documents ...*Document) (*Document, string, error) {
	if err := checkAbi(); err != nil {
		return nil, "", err
	}
	count, err := number(len(documents), "count")
	if err != nil {
		return nil, "", err
	}
	for i, document := range documents {
		if document == nil {
			return nil, "", invalidArgument(fmt.Sprintf("document %d is nil", i))
		}
	}
	unlock := readLock(documents...)
	defer unlock()
	handles := make([]C.uintptr_t, len(documents)+1)
	for i, document := range documents {
		if document.handle == 0 {
			return nil, "", ErrClosed
		}
		handles[i] = document.handle
	}
	native := options.native()
	var report *C.char
	var length C.size_t
	d := &Document{}
	if err := call(func() C.awz_status {
		return C.go_document_merge_with(&handles[0], count, &native, &d.handle, &report, &length)
	}); err != nil {
		return nil, "", err
	}
	return d, takeText(report, length), nil
}

// ExtractPagesWith copies count pages from first into a new document with import options, for
// example to split this one.
func (d *Document) ExtractPagesWith(first, count int, options ImportOptions) (*Document, error) {
	from, err := number(first, "first")
	if err != nil {
		return nil, err
	}
	n, err := number(count, "count")
	if err != nil {
		return nil, err
	}
	native := options.native()
	part := &Document{}
	if err := d.with(func(h C.uintptr_t) C.awz_status {
		return C.go_document_extract_pages_with(h, from, n, &native, &part.handle)
	}); err != nil {
		return nil, err
	}
	return part, nil
}

// InsertPagesWith copies count pages of source, which may be d itself, from first to index with
// import options. It returns the import report as JSON.
func (d *Document) InsertPagesWith(index int, source *Document, first, count int, options ImportOptions) (string, error) {
	at, err := number(index, "index")
	if err != nil {
		return "", err
	}
	from, err := number(first, "first")
	if err != nil {
		return "", err
	}
	n, err := number(count, "count")
	if err != nil {
		return "", err
	}
	native := options.native()
	var report *C.char
	var length C.size_t
	if err := d.withSource(source, func(h, s C.uintptr_t) C.awz_status {
		return C.go_document_insert_pages_with(h, at, s, from, n, &native, &report, &length)
	}); err != nil {
		return "", err
	}
	return takeText(report, length), nil
}

// ReorderPages puts the pages in a new order: for each new position, the current index of its
// page. ReorderPages(1, 0) swaps two pages.
func (d *Document) ReorderPages(order ...int) error {
	count, err := number(len(order), "count")
	if err != nil {
		return err
	}
	values := make([]C.int32_t, len(order)+1)
	for i, page := range order {
		if values[i], err = number(page, "order"); err != nil {
			return err
		}
	}
	return d.with(func(h C.uintptr_t) C.awz_status { return C.go_document_reorder_pages(h, &values[0], count) })
}

// OutlineParts lists the parts a split by the bookmarks of level, 1 for the top level, makes: a
// JSON array of name, first and count objects in page order. Pass first and count to
// ExtractPagesWith.
func (d *Document) OutlineParts(level int) (string, error) {
	at, err := number(level, "level")
	if err != nil {
		return "", err
	}
	return d.json(func(h C.uintptr_t, json **C.char, length *C.size_t) C.awz_status {
		return C.go_document_outline_parts(h, at, json, length)
	})
}

// stampOptions fills an awz_stamp_options struct. Call release when the call is done.
func stampOptions(options StampOptions) (native C.awz_stamp_options, release func(), err error) {
	font, err := cOptional(options.Font)
	if err != nil {
		return native, nil, err
	}
	color, err := cOptional(options.Color)
	if err != nil {
		free(font)
		return native, nil, err
	}
	// A Go value starts with every byte zero, padding too, as the header asks.
	native.size = C.size_t(unsafe.Sizeof(native))
	native.position = C.awz_stamp_position(options.Position)
	native.font = font
	native.font_size = C.double(options.FontSize)
	native.color = color
	native.rotation = C.double(options.Rotation)
	if options.Opacity != nil {
		native.opacity = C.double(*options.Opacity)
		native.set |= C.AWZ_STAMP_SET_OPACITY
	}
	if options.Margins != nil {
		native.margin_x = C.double(options.Margins[0])
		native.margin_y = C.double(options.Margins[1])
		native.set |= C.AWZ_STAMP_SET_MARGINS
	}
	if options.Behind {
		native.behind = 1
	}
	return native, func() { free(font); free(color) }, nil
}

// StampWithFont places a line of text in an embedded font on one page, or on every page with
// page = -1, for text the standard fonts cannot show. font holds the bytes of a TrueType or
// OpenType file; options.Font must be empty.
func (d *Document) StampWithFont(page int, text string, font []byte, options StampOptions) error {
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
	var data *C.uint8_t
	if len(font) > 0 {
		data = (*C.uint8_t)(unsafe.Pointer(&font[0]))
	}
	err = d.with(func(h C.uintptr_t) C.awz_status {
		return C.go_document_stamp_with_font(h, index, value, data, C.size_t(len(font)), &native)
	})
	runtime.KeepAlive(font)
	return err
}

// AddAttachmentWith embeds a file with a preset, on a page, as an icon or in a portfolio folder.
// An empty name is left out, for a preset with a default name such as PresetOriginalEmail.
func (d *Document) AddAttachmentWith(name string, content []byte, options AttachmentOptions) error {
	var texts []*C.char
	defer func() {
		for _, text := range texts {
			free(text)
		}
	}()
	hold := func(text string) (*C.char, error) {
		value, err := cOptional(text)
		if value != nil {
			texts = append(texts, value)
		}
		return value, err
	}
	file, err := hold(name)
	if err != nil {
		return err
	}
	var native C.awz_attachment_options
	native.size = C.size_t(unsafe.Sizeof(native))
	native.preset = C.awz_attachment_preset(options.Preset)
	native.einvoice_profile = C.awz_einvoice_profile(options.EInvoiceProfile)
	native.relationship = C.awz_relationship(options.Relationship)
	if native.mime_type, err = hold(options.MimeType); err != nil {
		return err
	}
	if native.description, err = hold(options.Description); err != nil {
		return err
	}
	if native.folder, err = hold(options.Folder); err != nil {
		return err
	}
	if options.Page != nil {
		if native.page, err = pageIndex(*options.Page); err != nil {
			return err
		}
		native.set |= C.AWZ_ATTACHMENT_SET_PAGE
	}
	if options.Icon != nil {
		native.icon = C.awz_attachment_icon(options.Icon.Icon)
		native.x = C.double(options.Icon.X)
		native.y = C.double(options.Icon.Y)
		native.width = C.double(options.Icon.Width)
		native.height = C.double(options.Icon.Height)
	}
	var data *C.uint8_t
	if len(content) > 0 {
		data = (*C.uint8_t)(unsafe.Pointer(&content[0]))
	}
	err = d.with(func(h C.uintptr_t) C.awz_status {
		return C.go_document_add_attachment_with(h, file, data, C.size_t(len(content)), &native)
	})
	runtime.KeepAlive(content)
	return err
}

// Portfolio returns the portfolio settings as JSON: portfolio, view, initial_file, fields, sort and
// folders. A document that is not a portfolio gives "portfolio": false with the other keys empty.
func (d *Document) Portfolio() (string, error) {
	return d.json(func(h C.uintptr_t, json **C.char, length *C.size_t) C.awz_status { return C.go_document_portfolio(h, json, length) })
}

// SetPortfolio makes the document a portfolio with the settings of a JSON object: view,
// initial_file, fields, sort and folders. Keys that are left out keep their values. The JSON text
// null makes it an ordinary document again; the attachments stay.
func (d *Document) SetPortfolio(json string) error {
	return d.text(json, func(h C.uintptr_t, text *C.char) C.awz_status { return C.go_document_set_portfolio(h, text) })
}

// ShrinkWith saves the document as small as needed to fit maxBytes, with the image scales of the
// options. The document does not change.
func (d *Document) ShrinkWith(maxBytes int, options ShrinkOptions) (ShrunkFile, error) {
	if maxBytes < 0 {
		return ShrunkFile{}, invalidArgument(fmt.Sprintf("maxBytes %d is negative", maxBytes))
	}
	var native C.awz_shrink_options
	native.size = C.size_t(unsafe.Sizeof(native))
	pixels, err := number(options.MinimumPixels, "MinimumPixels")
	if err != nil {
		return ShrunkFile{}, err
	}
	native.minimum_pixels = pixels
	if len(options.Scales) > 0 {
		count, err := number(len(options.Scales), "count")
		if err != nil {
			return ShrunkFile{}, err
		}
		// The struct goes to C, so the array it points to must be C memory.
		scales := unsafe.Slice((*C.double)(C.malloc(C.size_t(len(options.Scales))*C.size_t(unsafe.Sizeof(C.double(0))))), len(options.Scales))
		defer C.free(unsafe.Pointer(&scales[0]))
		for i, scale := range options.Scales {
			scales[i] = C.double(scale)
		}
		native.scales = &scales[0]
		native.scale_count = count
	}
	if len(options.JpegQualities) > 0 {
		count, err := number(len(options.JpegQualities), "count")
		if err != nil {
			return ShrunkFile{}, err
		}
		qualities := unsafe.Slice((*C.int32_t)(C.malloc(C.size_t(len(options.JpegQualities))*C.size_t(unsafe.Sizeof(C.int32_t(0))))), len(options.JpegQualities))
		defer C.free(unsafe.Pointer(&qualities[0]))
		for i, quality := range options.JpegQualities {
			value, err := number(quality, "JpegQualities")
			if err != nil {
				return ShrunkFile{}, err
			}
			qualities[i] = value
		}
		native.jpeg_qualities = &qualities[0]
		native.jpeg_quality_count = count
	}
	if options.Lossless {
		native.lossless = 1
	}
	// The library writes the quality through a pointer in the struct, so it must point to C memory.
	quality := (*C.int32_t)(C.malloc(C.size_t(unsafe.Sizeof(C.int32_t(0)))))
	defer C.free(unsafe.Pointer(quality))
	*quality = 0
	native.out_jpeg_quality = quality
	// The optimize options and the report pointer are in the struct too, so they are C memory.
	var report **C.char
	if options.Optimize != nil {
		optimize := (*C.awz_optimize_options)(C.malloc(C.size_t(unsafe.Sizeof(C.awz_optimize_options{}))))
		defer C.free(unsafe.Pointer(optimize))
		if err := options.Optimize.fill(optimize); err != nil {
			return ShrunkFile{}, err
		}
		report = (**C.char)(C.malloc(C.size_t(unsafe.Sizeof(uintptr(0)))))
		defer C.free(unsafe.Pointer(report))
		*report = nil
		native.optimize = optimize
		native.out_optimize_report = report
	}
	var block *C.uint8_t
	var length C.size_t
	var reached C.int32_t
	var scale C.double
	if err := d.with(func(h C.uintptr_t) C.awz_status {
		return C.go_document_shrink_with(h, C.size_t(maxBytes), &native, &block, &length, &reached, &scale)
	}); err != nil {
		return ShrunkFile{}, err
	}
	result := ShrunkFile{PDF: takeBytes(block, length), Reached: reached != 0, Scale: float64(scale), JpegQuality: int(*quality)}
	if report != nil && *report != nil {
		result.OptimizeReport = C.GoString(*report)
		C.awz_free(unsafe.Pointer(*report))
	}
	return result, nil
}
