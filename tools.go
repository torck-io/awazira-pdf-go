package awazirapdf

/*
#include <stdlib.h>
#include "awazira_pdf.h"

// Imposition, text compare and optimize, with handles as uintptr_t (see awazirapdf.go).
static awz_status go_document_optimize_with(uintptr_t d, const awz_optimize_options *options, uint8_t **pdf, size_t *length, char **report, size_t *report_length) { return awz_document_optimize_with((awz_document *)d, options, pdf, length, report, report_length); }
static awz_status go_document_impose(uintptr_t d, const char *options, uint8_t **pdf, size_t *length) { return awz_document_impose((awz_document *)d, options, pdf, length); }
static awz_status go_document_compare_text(uintptr_t before, uintptr_t after, const char *options, char **json, size_t *json_length, uint8_t **report, size_t *report_length) { return awz_document_compare_text((awz_document *)before, (awz_document *)after, options, json, json_length, report, report_length); }
*/
import "C"

import "unsafe"

// OptimizePreset is the preset of OptimizeOptions: the steps that run and the values of the image steps.
type OptimizePreset int

// The presets.
const (
	// OptimizeDefault runs every step but removing the metadata; images above 450 dpi are
	// resampled to 300 dpi, photos stored as JPEG at quality 85. It is the same as the print preset.
	OptimizeDefault OptimizePreset = 0
	// OptimizeLossless runs the lossless steps only: no step changes image pixels.
	OptimizeLossless OptimizePreset = 1
	// OptimizeScreen is the default with images above 225 dpi resampled to 150 dpi and photos at quality 75.
	OptimizeScreen OptimizePreset = 2
	// OptimizeSmallest runs every step, with images above 144 dpi resampled to 96 dpi, photos at
	// quality 60 and the metadata removed.
	OptimizeSmallest OptimizePreset = 3
)

// OptimizeStep is a step of OptimizeWith, as a bit; combine steps with |.
type OptimizeStep uint32

// The steps.
const (
	StepRemoveUnusedObjects OptimizeStep = 1   // removes objects that nothing refers to; lossless
	StepObjectStreams       OptimizeStep = 2   // packs objects into compressed object streams; lossless
	StepRecompressStreams   OptimizeStep = 4   // stores poorly compressed streams with the best Flate level; lossless
	StepRemoveDuplicates    OptimizeStep = 8   // stores identical streams once; lossless
	StepMergeFontSubsets    OptimizeStep = 16  // merges the subsets of one font program; lossless
	StepRemoveThumbnails    OptimizeStep = 32  // removes the page thumbnails; lossless
	StepCropImages          OptimizeStep = 64  // crops each image to its visible area; changes image pixels
	StepResampleImages      OptimizeStep = 128 // resamples images above the threshold; changes image pixels
	StepJpegImages          OptimizeStep = 256 // stores photos as baseline JPEG; changes image pixels
	StepRemoveMetadata      OptimizeStep = 512 // removes the XMP metadata and private application data
)

// OptimizeOptions sets the steps of OptimizeWith: a preset, the steps switched on or off over it,
// and the values of the image steps. A zero value keeps the value of the preset.
type OptimizeOptions struct {
	Preset              OptimizePreset // the preset the other fields change
	On                  OptimizeStep   // the steps to run although the preset leaves them out
	Off                 OptimizeStep   // the steps to leave out although the preset runs them
	JpegQuality         int            // the JPEG quality of photos, from 1 to 100
	JpegForScreenshots  bool           // lets 8-bit images with few colours be stored as JPEG too
	ImageDpi            float64        // the resolution in pixels per inch that resampled images get
	ImageDpiThreshold   float64        // the resolution above which an image is resampled
	BilevelDpi          float64        // the resolution that resampled 1-bit images get; 0 for 600
	BilevelDpiThreshold float64        // the resolution above which a 1-bit image is resampled; 0 for 900
}

// OptimizedFile is what OptimizeWith made.
type OptimizedFile struct {
	PDF    []byte // the optimized file; the original when no smaller file came out
	Report string // the report as JSON: size, originalSize, keptOriginal, bytesSaved, skippedSteps and the counts
}

// fill fills an awz_optimize_options struct, which may be C memory.
func (o OptimizeOptions) fill(native *C.awz_optimize_options) error {
	quality, err := number(o.JpegQuality, "JpegQuality")
	if err != nil {
		return err
	}
	*native = C.awz_optimize_options{}
	native.size = C.size_t(unsafe.Sizeof(*native))
	native.preset = C.awz_optimize_preset(o.Preset)
	native.steps_on = C.uint32_t(o.On)
	native.steps_off = C.uint32_t(o.Off)
	native.jpeg_quality = quality
	native.jpeg_for_screenshots = cFlag(o.JpegForScreenshots)
	native.image_dpi = C.double(o.ImageDpi)
	native.image_dpi_threshold = C.double(o.ImageDpiThreshold)
	native.bilevel_dpi = C.double(o.BilevelDpi)
	native.bilevel_dpi_threshold = C.double(o.BilevelDpiThreshold)
	return nil
}

// OptimizeWith makes the file smaller with the steps of a preset, each with a switch of its own,
// and reports what each step did. The document does not change; the same options give the bytes
// of PdfOptimize.Optimize in .NET. A signed file gives AWZ_ERROR_INVALID_ARGUMENT.
func (d *Document) OptimizeWith(options OptimizeOptions) (OptimizedFile, error) {
	var native C.awz_optimize_options
	if err := options.fill(&native); err != nil {
		return OptimizedFile{}, err
	}
	var block *C.uint8_t
	var length C.size_t
	var report *C.char
	var reportLength C.size_t
	if err := d.with(func(h C.uintptr_t) C.awz_status {
		return C.go_document_optimize_with(h, &native, &block, &length, &report, &reportLength)
	}); err != nil {
		return OptimizedFile{}, err
	}
	return OptimizedFile{PDF: takeBytes(block, length), Report: takeText(report, reportLength)}, nil
}

// TextComparison is what CompareText made.
type TextComparison struct {
	// Diff is the diff as JSON: equal, wordsBefore, wordsAfter and changes.
	Diff string
	// Report is the report file, or nil when it was not asked for.
	Report []byte
}

// Impose places the pages onto new sheets: several pages per sheet (n-up), a booklet, or each page
// scaled to a paper size. It returns the new PDF file; the document does not change.
//
// optionsJSON is a JSON object, such as {"layout":"n-up","pagesPerSheet":2,"sheet":"A4"}, as for
// impose() in the browser package. An empty string places two pages per sheet. Options that are
// not valid give AWZ_ERROR_INVALID_ARGUMENT.
func (d *Document) Impose(optionsJSON string) ([]byte, error) {
	options, err := cOptional(optionsJSON)
	if err != nil {
		return nil, err
	}
	defer free(options)
	var block *C.uint8_t
	var length C.size_t
	if err := d.with(func(h C.uintptr_t) C.awz_status { return C.go_document_impose(h, options, &block, &length) }); err != nil {
		return nil, err
	}
	return takeBytes(block, length), nil
}

// CompareText compares the text of this version with a newer one, word by word. Neither document
// changes; after may be this document.
//
// optionsJSON is a JSON object, such as {"ignoreCase":true}, or an empty string. With report, the
// result also holds a report file: a summary page, then both versions side by side with the
// changes highlighted.
func (d *Document) CompareText(after *Document, optionsJSON string, report bool) (TextComparison, error) {
	options, err := cOptional(optionsJSON)
	if err != nil {
		return TextComparison{}, err
	}
	defer free(options)
	var json *C.char
	var jsonLength C.size_t
	var block *C.uint8_t
	var length C.size_t
	if err := d.withSource(after, func(h, a C.uintptr_t) C.awz_status {
		if !report {
			return C.go_document_compare_text(h, a, options, &json, &jsonLength, nil, nil)
		}
		return C.go_document_compare_text(h, a, options, &json, &jsonLength, &block, &length)
	}); err != nil {
		return TextComparison{}, err
	}
	result := TextComparison{Diff: takeText(json, jsonLength)}
	if report {
		result.Report = takeBytes(block, length)
	}
	return result, nil
}
