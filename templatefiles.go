package awazirapdf

/*
#include <stdlib.h>
#include "awazira_pdf.h"

// The template calls with options, with handles as uintptr_t (see awazirapdf.go).
static awz_status go_template_parse_with_options(const char *axt, const awz_template_options *options, uintptr_t *out) { return awz_template_parse_with_options(axt, options, (awz_template **)out); }
static awz_status go_render_with_options(const char *axt, const char *json, const char *culture, const awz_template_options *options, uint8_t **pdf, size_t *length) { return awz_render_with_options(axt, json, culture, options, pdf, length); }
*/
import "C"

import (
	"strings"
	"unsafe"
)

// TemplateFiles says where a template reads its includes, images and style sheets. The zero value
// reads files under the working directory of the process. It refuses absolute paths, paths outside
// that folder and URLs. Data URIs always work.
type TemplateFiles struct {
	BasePath             string   // the folder that relative paths start from; "" for the working directory
	FilesOff             bool     // read no files: only data URIs, and URLs with AllowURLs
	AllowAbsolutePaths   bool     // read absolute paths and file: URIs too
	AllowOutsideBasePath bool     // read relative paths that lead out of the base path, such as ../shared/logo.png
	AllowURLs            bool     // load https:// URLs; without AllowedBaseURLs every https:// URL loads
	AllowHTTP            bool     // load http:// URLs too; it needs AllowURLs
	AllowedBaseURLs      []string // the URLs that references must start with, such as https://cdn.example.com/assets/
	MaxDataURIBytes      *uint64  // the largest decoded data URI in bytes; nil for 16 MiB, and 0 refuses data URIs that hold data

	Resources    []TemplateResource // files held in memory; a template looks a reference up here first, also with FilesOff
	Translations string             // the translations of the t:key keys as JSON: culture, namespace, locales file; "" for none
}

// TemplateResource is a file held in memory that a template names by reference.
type TemplateResource struct {
	Reference string // the reference the template uses, such as "img/logo.png" or "parts/footer.axt"
	Data      []byte // the bytes of the file; the library copies them
	MediaType string // the media type, such as "image/png"; "" for the type of the extension
}

func templateOptions(files TemplateFiles, blocks *cBlocks) (*C.awz_template_options, error) {
	for _, url := range files.AllowedBaseURLs {
		if strings.ContainsAny(url, "\r\n") {
			return nil, invalidArgument("an allowed base URL may not hold a line break")
		}
	}
	block, err := blocks.zeroed(unsafe.Sizeof(C.awz_template_options{}))
	if err != nil {
		return nil, err
	}
	native := (*C.awz_template_options)(block)
	native.size = C.size_t(unsafe.Sizeof(*native))
	if err := blocks.texts([]textField{
		{files.BasePath, &native.base_path},
		{strings.Join(files.AllowedBaseURLs, "\n"), &native.allowed_base_urls},
		{files.Translations, &native.translations},
	}); err != nil {
		return nil, err
	}
	if len(files.Resources) > 0 {
		var entry C.awz_template_resource
		array, err := blocks.zeroed(uintptr(len(files.Resources)) * unsafe.Sizeof(entry))
		if err != nil {
			return nil, err
		}
		entries := unsafe.Slice((*C.awz_template_resource)(array), len(files.Resources))
		for i, resource := range files.Resources {
			entries[i].size = C.size_t(unsafe.Sizeof(entry))
			// An empty reference stays NULL, so the library names the entry that has none.
			if err := blocks.texts([]textField{{resource.Reference, &entries[i].reference}, {resource.MediaType, &entries[i].media_type}}); err != nil {
				return nil, err
			}
			entries[i].data, entries[i].length = blocks.bytes(resource.Data)
		}
		native.resources = (*C.awz_template_resource)(array)
		native.resource_count = C.size_t(len(files.Resources))
	}
	native.files_off = cBool(files.FilesOff)
	native.allow_absolute_paths = cBool(files.AllowAbsolutePaths)
	native.allow_outside_base_path = cBool(files.AllowOutsideBasePath)
	native.allow_urls = cBool(files.AllowURLs)
	native.allow_http = cBool(files.AllowHTTP)
	if files.MaxDataURIBytes != nil {
		native.set |= C.AWZ_TEMPLATE_SET_MAX_DATA_URI_BYTES
		native.max_data_uri_bytes = C.size_t(*files.MaxDataURIBytes)
	}
	return native, nil
}

func cBool(value bool) C.int32_t {
	if value {
		return 1
	}
	return 0
}

// ParseTemplateWith parses and checks a template that reads its includes, images and style sheets
// as files says. The template keeps the options for every render.
func ParseTemplateWith(axt string, files TemplateFiles) (*Template, error) {
	if err := checkAbi(); err != nil {
		return nil, err
	}
	source, err := cString(axt)
	if err != nil {
		return nil, err
	}
	defer free(source)
	var blocks cBlocks
	defer blocks.free()
	native, err := templateOptions(files, &blocks)
	if err != nil {
		return nil, err
	}
	t := &Template{}
	if err := call(func() C.awz_status { return C.go_template_parse_with_options(source, native, &t.handle) }); err != nil {
		return nil, err
	}
	return t, nil
}

// RenderWith parses a template and renders it in one call, reading its includes, images and style
// sheets as files says. An empty json renders without data; an empty culture uses the lang of the
// template.
func RenderWith(axt, json, culture string, files TemplateFiles) ([]byte, error) {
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
	var blocks cBlocks
	defer blocks.free()
	native, err := templateOptions(files, &blocks)
	if err != nil {
		return nil, err
	}
	var block *C.uint8_t
	var length C.size_t
	if err := call(func() C.awz_status { return C.go_render_with_options(source, data, name, native, &block, &length) }); err != nil {
		return nil, err
	}
	return takeBytes(block, length), nil
}
