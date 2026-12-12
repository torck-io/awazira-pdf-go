/*
 * awazira_pdf.h: the C API of Awazira.PDF, the library libawazira_pdf (awazira_pdf.dll on Windows).
 *
 * GENERATED from src/Awazira.Pdf.Native by tests/Awazira.Pdf.Native.Tests (HeaderGenerator);
 * do not edit. Regenerate with AWAZIRA_PDF_UPDATE_HEADER=1 dotnet test tests/Awazira.Pdf.Native.Tests
 *
 * Conventions
 * - Strings are NUL-terminated UTF-8, in and out.
 * - Calling convention: every function uses the C calling convention (cdecl), on every
 *   target. On x64, Arm64 and every Unix target, there is only one convention, so nothing
 *   changes there. On 32-bit Windows (x86), each declaration names it with AWZ_CALL,
 *   which is __cdecl there and empty elsewhere, so a caller compiled with /Gz or /Gr
 *   still calls the library correctly. The exported names have no x86 decoration: the
 *   DLL exports awz_free, not _awz_free or _awz_free@4. The x86 import library adds the
 *   usual leading underscore of the C symbol (_awz_free), as for any cdecl function.
 * - Functions that can fail return awz_status: AWZ_OK (0) or an error. After an error,
 *   awz_last_error_message() describes it; each thread has its own last error.
 * - Out-parameters are set to NULL / 0 first, so they never hold garbage after an error.
 * - Memory: blocks the library returns (PDF bytes, text, JSON) belong to the caller, who
 *   frees each once with awz_free(). Handles are freed with their own *_free function.
 *   Strings returned as const char* belong to the library and are never freed.
 *   Input buffers are copied or only read during the call; the caller keeps ownership.
 * - Threads: every function may be called from any thread. Calls on the same handle are
 *   serialised by the library (one waits for the other), so sharing a handle is safe but
 *   not parallel; use one handle per thread for parallel work. A handle must not be used
 *   after it was freed; doing so returns AWZ_ERROR_INVALID_HANDLE instead of crashing.
 * - Runtime: the library contains the .NET runtime (Native AOT); nothing else needs to be
 *   installed, except ICU (libicu) on Linux: it is required for culture data, and when it
 *   is missing the runtime ends the process the first time it needs it, unless the host
 *   sets DOTNET_SYSTEM_GLOBALIZATION_INVARIANT=1 (then only the invariant culture exists).
 * - Handles are numbers from a table, not pointers. The last error message of a thread is
 *   released by the next call on that thread that can fail, or when the thread ends. The
 *   awz_*_free functions keep it, unless their handle is not valid.
 * - Document builder (awz_builder_*): a builder owns its pages and elements, and
 *   awz_builder_free releases them all. Numbers are points. Colours are strings like "#1F3A5F". Option
 *   structs start with a size field: set it to sizeof the struct, so the struct can grow
 *   without breaking older programs. Zero and NULL mean "not set". To say an explicit 0 or
 *   an explicit off, name the field in the set mask that follows the size field. Clear a
 *   struct with memset before you fill it: an older library refuses a larger struct when
 *   the bytes it does not know are not zero, and that includes padding.
 * - Stability: the page "Stability of the C interface" (native/stability) of the
 *   Awazira.PDF documentation lists the stable functions, structs and values. A function
 *   that is not on that list is provisional.
 */
#ifndef AWAZIRA_PDF_H
#define AWAZIRA_PDF_H

#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

#ifndef AWZ_API
#  if defined(_WIN32)
#    define AWZ_API __declspec(dllimport)
#  else
#    define AWZ_API
#  endif
#endif

/* The calling convention of every function: cdecl, named on 32-bit Windows (x86) only. */
#ifndef AWZ_CALL
#  if defined(_M_IX86) || (defined(_WIN32) && defined(__i386__))
#    define AWZ_CALL __cdecl
#  else
#    define AWZ_CALL
#  endif
#endif

/**
 * The ABI version of this header; compare it with awz_abi_version() after loading the library.
 */
#define AWZ_ABI_VERSION 1u

/**
 * A compiled AXT template, from awz_template_parse. Render it as often as needed, with different
 * data; free it with awz_template_free.
 */
typedef struct awz_template awz_template;

/**
 * An open PDF document, from awz_document_open, awz_document_open_file or
 * awz_template_render_document. Free it with awz_document_free.
 */
typedef struct awz_document awz_document;

/**
 * A document under construction, from awz_builder_new. It owns every awz_page and awz_elem handle
 * made from it. Free it with awz_builder_free.
 */
typedef struct awz_builder awz_builder;

/**
 * A run of pages with one size, margins, header and footer, from awz_builder_add_page. Content that
 * does not fit continues on more pages of the same kind. The document owns it.
 */
typedef struct awz_page awz_page;

/**
 * One element of a document under construction: a column, row, text, heading, image, SVG drawing,
 * table or list. The document owns it.
 */
typedef struct awz_elem awz_elem;

/**
 * A signing batch for the caller's own signer, from awz_signing_batch_new: many files signed with
 * one call of the signer, such as one PIN entry or one approval. Free it with
 * awz_signing_batch_free.
 */
typedef struct awz_signing_batch awz_signing_batch;

/**
 * An XAdES or CAdES signature for the caller's own signer, from awz_ades_signing_new: it hands out
 * the hash and takes the signature value. Free it with awz_ades_signing_free.
 */
typedef struct awz_ades_signing awz_ades_signing;

/**
 * The result of every function that can fail. Zero is success; on any other value the function
 * stored a message that awz_last_error_message returns on the same thread.
 */
typedef enum awz_status {
    /**
     * The call succeeded.
     */
    AWZ_OK = 0,
    /**
     * An argument is not valid: a required pointer is NULL, a page index is out of range, a field
     * name is already used or a culture is unknown.
     */
    AWZ_ERROR_INVALID_ARGUMENT = 1,
    /**
     * The handle was never returned by the library, or was freed already.
     */
    AWZ_ERROR_INVALID_HANDLE = 2,
    /**
     * The bytes are not a PDF file the library can read.
     */
    AWZ_ERROR_PDF = 3,
    /**
     * The AXT template has errors; the message lists them with line and column.
     */
    AWZ_ERROR_TEMPLATE = 4,
    /**
     * The data cannot be read: JSON that is not valid or has the wrong shape, or an image, font or
     * SVG drawing the library cannot decode.
     */
    AWZ_ERROR_DATA = 5,
    /**
     * A named item, such as a form field, does not exist.
     */
    AWZ_ERROR_NOT_FOUND = 6,
    /**
     * A file could not be read or written.
     */
    AWZ_ERROR_IO = 7,
    /**
     * The content does not fit where it has to go, for example a row taller than a page.
     */
    AWZ_ERROR_LAYOUT = 8,
    /**
     * Memory ran out, or the thread stack is too small for the nesting of the document.
     */
    AWZ_ERROR_OUT_OF_MEMORY = 9,
    /**
     * The handle is live, but the call takes another kind of handle, for example a table where it
     * needs a column.
     */
    AWZ_ERROR_WRONG_HANDLE_KIND = 10,
    /**
     * The file or the invoice does not meet a standard, and the library cannot fix it; the message
     * lists the failures.
     */
    AWZ_ERROR_CONFORMANCE = 11,
    /**
     * The file is encrypted, and the password or certificate does not open it; or the call needs
     * the owner password, a file the library can decrypt, or a file without encryption.
     */
    AWZ_ERROR_ENCRYPTION = 12,
    /**
     * The document cannot take the signature: the field is signed already, a certification
     * signature or a lock forbids more signatures, or the time-stamping service fails.
     */
    AWZ_ERROR_SIGNATURE = 13,
    /**
     * The call uses a locked feature, and no valid licence enables it; the message names the
     * feature, says why the licence does not apply and how to provide one.
     */
    AWZ_ERROR_LICENSE = 14,
    /**
     * This platform does not support the call, for example signing in a runtime without the
     * cryptography it needs. It is not a licence problem.
     */
    AWZ_ERROR_UNSUPPORTED = 15,
    /**
     * An unexpected error inside the library; the message has the details.
     */
    AWZ_ERROR_INTERNAL = 100,
} awz_status;

/**
 * The kind of signature of an awz_ades_signing: an XML signature (XAdES) or a CMS signature (CAdES,
 * a .p7m file).
 */
typedef enum awz_ades_format {
    /**
     * An XML signature inside the document, as awz_xml_sign makes it.
     */
    AWZ_ADES_XADES = 0,
    /**
     * A CMS signature around the content, as awz_p7m_sign makes it.
     */
    AWZ_ADES_CADES = 1,
} awz_ades_format;

/**
 * Where an XML signature goes and which signed properties it carries.
 */
typedef enum awz_xades_profile {
    /**
     * An enveloped signature as the last child of the root element, with the signed properties of
     * XAdES baseline B-B; the default.
     */
    AWZ_XADES_GENERIC = 0,
    /**
     * A UBL 2.1 invoice or credit note: the signature goes into a UBL extension, and a
     * cac:Signature in the document refers to it.
     */
    AWZ_XADES_UBL = 1,
    /**
     * A Spanish Facturae invoice: XAdES-EPES with the Facturae signature policy 3.1 and the claimed
     * role emisor, unless claimed_role names another.
     */
    AWZ_XADES_FACTURAE = 2,
    /**
     * An Italian FatturaPA invoice: XAdES-BES as the last child of the root element.
     */
    AWZ_XADES_FATTURAPA = 3,
} awz_xades_profile;

/**
 * A standard page size.
 */
typedef enum awz_page_size {
    /**
     * ISO A0, 841 by 1189 mm.
     */
    AWZ_PAGE_A0 = 0,
    /**
     * ISO A1, 594 by 841 mm.
     */
    AWZ_PAGE_A1 = 1,
    /**
     * ISO A2, 420 by 594 mm.
     */
    AWZ_PAGE_A2 = 2,
    /**
     * ISO A3, 297 by 420 mm.
     */
    AWZ_PAGE_A3 = 3,
    /**
     * ISO A4, 210 by 297 mm.
     */
    AWZ_PAGE_A4 = 4,
    /**
     * ISO A5, 148 by 210 mm.
     */
    AWZ_PAGE_A5 = 5,
    /**
     * ISO A6, 105 by 148 mm.
     */
    AWZ_PAGE_A6 = 6,
    /**
     * ISO B4, 250 by 353 mm.
     */
    AWZ_PAGE_B4 = 7,
    /**
     * ISO B5, 176 by 250 mm.
     */
    AWZ_PAGE_B5 = 8,
    /**
     * US Letter, 8.5 by 11 inches.
     */
    AWZ_PAGE_LETTER = 9,
    /**
     * US Legal, 8.5 by 14 inches.
     */
    AWZ_PAGE_LEGAL = 10,
    /**
     * US Tabloid, 11 by 17 inches.
     */
    AWZ_PAGE_TABLOID = 11,
} awz_page_size;

/**
 * A horizontal alignment.
 */
typedef enum awz_align {
    /**
     * Not set: the element takes the alignment of its parent.
     */
    AWZ_ALIGN_DEFAULT = 0,
    /**
     * Left.
     */
    AWZ_ALIGN_LEFT = 1,
    /**
     * Centred.
     */
    AWZ_ALIGN_CENTER = 2,
    /**
     * Right.
     */
    AWZ_ALIGN_RIGHT = 3,
    /**
     * Justified. Images and SVG drawings treat it as left.
     */
    AWZ_ALIGN_JUSTIFY = 4,
} awz_align;

/**
 * The side of the page that content continues on after a page break.
 */
typedef enum awz_break_to {
    /**
     * The next page, whichever side it is on.
     */
    AWZ_BREAK_TO_NEXT = 0,
    /**
     * A right-hand page: a page with an odd number. A blank page goes in when the next page is a
     * left-hand page.
     */
    AWZ_BREAK_TO_RIGHT = 1,
    /**
     * A left-hand page: a page with an even number. A blank page goes in when the next page is a
     * right-hand page.
     */
    AWZ_BREAK_TO_LEFT = 2,
} awz_break_to;

/**
 * A vertical alignment in a table cell or row cell.
 */
typedef enum awz_valign {
    /**
     * Not set: the layout default, top.
     */
    AWZ_VALIGN_DEFAULT = 0,
    /**
     * Top.
     */
    AWZ_VALIGN_TOP = 1,
    /**
     * Middle.
     */
    AWZ_VALIGN_MIDDLE = 2,
    /**
     * Bottom.
     */
    AWZ_VALIGN_BOTTOM = 3,
} awz_valign;

/**
 * The kind of marker of a list.
 */
typedef enum awz_list_style {
    /**
     * A bullet before each item.
     */
    AWZ_LIST_BULLET = 0,
    /**
     * A number with a full stop before each item.
     */
    AWZ_LIST_DECIMAL = 1,
} awz_list_style;

/**
 * The lines of a table; combine them with the | operator.
 */
typedef enum awz_table_lines {
    /**
     * No lines.
     */
    AWZ_LINES_NONE = 0,
    /**
     * A frame around the table.
     */
    AWZ_LINES_OUTER = 1,
    /**
     * A line below the head.
     */
    AWZ_LINES_HEAD = 2,
    /**
     * Lines between rows.
     */
    AWZ_LINES_ROWS = 4,
    /**
     * Lines between columns.
     */
    AWZ_LINES_COLUMNS = 8,
    /**
     * All of them.
     */
    AWZ_LINES_ALL = 15,
} awz_table_lines;

/**
 * The fields of awz_text_style whose zero is meant; combine them with the | operator.
 */
typedef enum awz_style_set {
    /**
     * font_size holds a value. Zero is refused.
     */
    AWZ_STYLE_SET_FONT_SIZE = 1,
    /**
     * line_height holds a value. Zero is refused.
     */
    AWZ_STYLE_SET_LINE_HEIGHT = 2,
    /**
     * bold holds a value: zero says "not bold".
     */
    AWZ_STYLE_SET_BOLD = 4,
    /**
     * italic holds a value: zero says "not italic".
     */
    AWZ_STYLE_SET_ITALIC = 8,
    /**
     * underline holds a value: zero says "not underlined".
     */
    AWZ_STYLE_SET_UNDERLINE = 16,
    /**
     * strike holds a value: zero says "not struck through".
     */
    AWZ_STYLE_SET_STRIKE = 32,
    /**
     * space_before holds a value: zero says "no space".
     */
    AWZ_STYLE_SET_SPACE_BEFORE = 64,
    /**
     * space_after holds a value: zero says "no space".
     */
    AWZ_STYLE_SET_SPACE_AFTER = 128,
} awz_style_set;

/**
 * The fields of awz_image_options whose zero is meant; combine them with the | operator.
 */
typedef enum awz_image_set {
    /**
     * width holds a value. Zero is refused.
     */
    AWZ_IMAGE_SET_WIDTH = 1,
    /**
     * height holds a value. Zero is refused.
     */
    AWZ_IMAGE_SET_HEIGHT = 2,
} awz_image_set;

/**
 * The fields of awz_cell_options whose zero is meant; combine them with the | operator.
 */
typedef enum awz_cell_set {
    /**
     * span holds a value. Zero is refused.
     */
    AWZ_CELL_SET_SPAN = 1,
    /**
     * row_span holds a value. Zero is refused.
     */
    AWZ_CELL_SET_ROW_SPAN = 2,
    /**
     * bold holds a value: zero says "not bold".
     */
    AWZ_CELL_SET_BOLD = 4,
    /**
     * font_size holds a value. Zero is refused.
     */
    AWZ_CELL_SET_FONT_SIZE = 8,
} awz_cell_set;

/**
 * The fields of awz_box_options whose zero is meant; combine them with the | operator.
 */
typedef enum awz_box_set {
    /**
     * padding holds a value: zero says "no padding".
     */
    AWZ_BOX_SET_PADDING = 1,
    /**
     * stroke_width holds a value: zero says "no border".
     */
    AWZ_BOX_SET_STROKE_WIDTH = 2,
    /**
     * radius holds a value: zero says "square corners".
     */
    AWZ_BOX_SET_RADIUS = 4,
    /**
     * space_before holds a value: zero says "no space".
     */
    AWZ_BOX_SET_SPACE_BEFORE = 8,
    /**
     * space_after holds a value: zero says "no space".
     */
    AWZ_BOX_SET_SPACE_AFTER = 16,
} awz_box_set;

/**
 * The fields of awz_page_options whose zero is meant; combine them with the | operator.
 */
typedef enum awz_page_set {
    /**
     * width holds a value. Zero is refused.
     */
    AWZ_PAGE_SET_WIDTH = 1,
    /**
     * height holds a value. Zero is refused.
     */
    AWZ_PAGE_SET_HEIGHT = 2,
    /**
     * landscape holds a value: zero says "portrait".
     */
    AWZ_PAGE_SET_LANDSCAPE = 4,
    /**
     * All four margin fields hold values: zero says "no margin".
     */
    AWZ_PAGE_SET_MARGINS = 8,
} awz_page_set;

/**
 * The fields of awz_row_options whose zero is meant.
 */
typedef enum awz_row_set {
    /**
     * gap holds a value: zero says "no gap".
     */
    AWZ_ROW_SET_GAP = 1,
} awz_row_set;

/**
 * The fields of awz_table_options whose zero is meant; combine them with the | operator.
 */
typedef enum awz_table_set {
    /**
     * lines holds a value: zero says "no lines".
     */
    AWZ_TABLE_SET_LINES = 1,
    /**
     * line_width holds a value. Zero is refused.
     */
    AWZ_TABLE_SET_LINE_WIDTH = 2,
    /**
     * Both padding fields hold values: zero says "no padding".
     */
    AWZ_TABLE_SET_PADDING = 4,
    /**
     * space_before holds a value: zero says "no space".
     */
    AWZ_TABLE_SET_SPACE_BEFORE = 8,
    /**
     * space_after holds a value: zero says "no space".
     */
    AWZ_TABLE_SET_SPACE_AFTER = 16,
} awz_table_set;

/**
 * The fields of awz_list_options whose zero is meant; combine them with the | operator.
 */
typedef enum awz_list_set {
    /**
     * start holds a value: zero says "count from 0".
     */
    AWZ_LIST_SET_START = 1,
    /**
     * indent holds a value: zero says "no indent".
     */
    AWZ_LIST_SET_INDENT = 2,
} awz_list_set;

/**
 * How the rule between flowing columns is drawn; CSS calls it column-rule-style.
 */
typedef enum awz_border_style {
    /**
     * One solid line; the default.
     */
    AWZ_BORDER_SOLID = 0,
    /**
     * Dashes three times as long as the line is wide, with gaps twice as long.
     */
    AWZ_BORDER_DASHED = 1,
    /**
     * Round dots as wide as the line, one line width apart.
     */
    AWZ_BORDER_DOTTED = 2,
    /**
     * Two solid lines, each a third of the width, with a third between them.
     */
    AWZ_BORDER_DOUBLE = 3,
    /**
     * Two shades that look carved into the page.
     */
    AWZ_BORDER_GROOVE = 4,
    /**
     * Two shades that look raised from the page.
     */
    AWZ_BORDER_RIDGE = 5,
    /**
     * Drawn as AWZ_BORDER_RIDGE, as CSS draws an inset column rule.
     */
    AWZ_BORDER_INSET = 6,
    /**
     * Drawn as AWZ_BORDER_GROOVE, as CSS draws an outset column rule.
     */
    AWZ_BORDER_OUTSET = 7,
} awz_border_style;

/**
 * The fields of awz_columns_options whose zero is meant; combine them with the | operator.
 */
typedef enum awz_columns_set {
    /**
     * gap holds a value: zero says "no gap".
     */
    AWZ_COLUMNS_SET_GAP = 1,
    /**
     * rule_width holds a value: zero says "no rule".
     */
    AWZ_COLUMNS_SET_RULE_WIDTH = 2,
} awz_columns_set;

/**
 * An e-invoice profile of ZUGFeRD 2.4 and 2.5.2 (Factur-X 1.08 and 1.09.2), XRechnung 3 and Peppol
 * BIS Billing 3.
 */
typedef enum awz_einvoice_profile {
    /**
     * Not set: the profile the XML names.
     */
    AWZ_EINVOICE_AUTO = 0,
    /**
     * MINIMUM: booking data only; the PDF is the legal invoice.
     */
    AWZ_EINVOICE_MINIMUM = 1,
    /**
     * BASIC WL: header and totals without lines; the PDF is the legal invoice.
     */
    AWZ_EINVOICE_BASIC_WL = 2,
    /**
     * BASIC: a simple invoice with lines.
     */
    AWZ_EINVOICE_BASIC = 3,
    /**
     * EN 16931 (COMFORT): the European core invoice.
     */
    AWZ_EINVOICE_EN16931 = 4,
    /**
     * EXTENDED: EN 16931 with more fields.
     */
    AWZ_EINVOICE_EXTENDED = 5,
    /**
     * XRECHNUNG: the German rules on top of EN 16931.
     */
    AWZ_EINVOICE_XRECHNUNG = 6,
    /**
     * PEPPOL: Peppol BIS Billing 3, the European network rules on top of EN 16931. UBL only, and
     * sent as plain XML: awz_einvoice_convert_xml writes it with AWZ_EINVOICE_SYNTAX_UBL, and
     * awz_document_create_einvoice refuses it, because Peppol has no PDF form.
     */
    AWZ_EINVOICE_PEPPOL = 7,
} awz_einvoice_profile;

/**
 * The XML syntax of an e-invoice.
 */
typedef enum awz_einvoice_syntax {
    /**
     * UN/CEFACT Cross Industry Invoice (CII), the syntax of ZUGFeRD and Factur-X; the default.
     */
    AWZ_EINVOICE_SYNTAX_CII = 0,
    /**
     * OASIS Universal Business Language 2.1 (UBL), the syntax of Peppol.
     */
    AWZ_EINVOICE_SYNTAX_UBL = 1,
    /**
     * ebInterface, the Austrian e-invoice syntax, written as version 6.1. Only
     * awz_einvoice_convert_xml writes it, and only with the EN 16931 profile;
     * awz_document_create_einvoice always embeds CII.
     */
    AWZ_EINVOICE_SYNTAX_EBINTERFACE = 2,
} awz_einvoice_syntax;

/**
 * The kind of gradient of an awz_paint fill.
 */
typedef enum awz_gradient {
    /**
     * A plain fill in one colour.
     */
    AWZ_GRADIENT_NONE = 0,
    /**
     * A straight gradient from fill to fill_to across the bounding box of the path.
     */
    AWZ_GRADIENT_LINEAR = 1,
    /**
     * A round gradient from fill in the centre of the bounding box to fill_to at its edge.
     */
    AWZ_GRADIENT_RADIAL = 2,
} awz_gradient;

/**
 * The fields of awz_paint whose zero is meant; combine them with the | operator.
 */
typedef enum awz_paint_set {
    /**
     * opacity holds a value: zero says "invisible".
     */
    AWZ_PAINT_SET_OPACITY = 1,
} awz_paint_set;

/**
 * The fields of awz_chart_options whose zero is meant; combine them with the | operator.
 */
typedef enum awz_chart_set {
    /**
     * value_min holds a value: zero says "the axis starts at 0".
     */
    AWZ_CHART_SET_VALUE_MIN = 1,
    /**
     * value_max holds a value: zero says "the axis ends at 0".
     */
    AWZ_CHART_SET_VALUE_MAX = 2,
} awz_chart_set;

/**
 * The fields of awz_toc_options whose zero is meant; combine them with the | operator.
 */
typedef enum awz_toc_set {
    /**
     * leaders holds a value: zero says "no dotted line to the page number".
     */
    AWZ_TOC_SET_LEADERS = 1,
    /**
     * links holds a value: zero says "entries are plain text".
     */
    AWZ_TOC_SET_LINKS = 2,
} awz_toc_set;

/**
 * Where a text stamp sits on the page as shown (crop box, rotation applied).
 */
typedef enum awz_stamp_position {
    /**
     * The centre of the page; the default.
     */
    AWZ_STAMP_CENTER = 0,
    /**
     * The top left corner.
     */
    AWZ_STAMP_TOP_LEFT = 1,
    /**
     * Centred at the top.
     */
    AWZ_STAMP_TOP_CENTER = 2,
    /**
     * The top right corner.
     */
    AWZ_STAMP_TOP_RIGHT = 3,
    /**
     * Centred at the left edge.
     */
    AWZ_STAMP_MIDDLE_LEFT = 4,
    /**
     * Centred at the right edge.
     */
    AWZ_STAMP_MIDDLE_RIGHT = 5,
    /**
     * The bottom left corner.
     */
    AWZ_STAMP_BOTTOM_LEFT = 6,
    /**
     * Centred at the bottom.
     */
    AWZ_STAMP_BOTTOM_CENTER = 7,
    /**
     * The bottom right corner.
     */
    AWZ_STAMP_BOTTOM_RIGHT = 8,
} awz_stamp_position;

/**
 * The fields of awz_stamp_options whose zero is meant; combine them with the | operator.
 */
typedef enum awz_stamp_set {
    /**
     * opacity holds a value: zero says "invisible".
     */
    AWZ_STAMP_SET_OPACITY = 1,
    /**
     * Both margin fields hold values: zero says "at the edge".
     */
    AWZ_STAMP_SET_MARGINS = 2,
} awz_stamp_set;

/**
 * The text shaper that turns the text of embedded fonts into glyphs.
 */
typedef enum awz_text_shaper {
    /**
     * The managed shaper of the library: Latin, Greek, Cyrillic, Hebrew, Arabic, Thai and Lao. It
     * is the default and needs no other file.
     */
    AWZ_TEXT_SHAPER_MANAGED = 0,
    /**
     * The HarfBuzz shaper: Devanagari and the other Indic scripts, Khmer, Myanmar, Tibetan and all
     * other complex scripts. It needs the HarfBuzz library (libHarfBuzzSharp) next to the library.
     */
    AWZ_TEXT_SHAPER_HARFBUZZ = 1,
} awz_text_shaper;

/**
 * What happens when a copied form field has the name of a field the target already has.
 */
typedef enum awz_field_conflict {
    /**
     * The copied field gets a new name, such as name_2; the default.
     */
    AWZ_FIELD_CONFLICT_RENAME = 0,
    /**
     * The copied field joins the existing field, so both show the same value.
     */
    AWZ_FIELD_CONFLICT_MERGE = 1,
    /**
     * The copied field is left out; its widgets stay as plain appearances.
     */
    AWZ_FIELD_CONFLICT_DROP = 2,
    /**
     * The call fails with AWZ_ERROR_INVALID_ARGUMENT and nothing is copied.
     */
    AWZ_FIELD_CONFLICT_FAIL = 3,
} awz_field_conflict;

/**
 * What happens to links whose target page is not copied.
 */
typedef enum awz_link_policy {
    /**
     * Links keep working where their target page is copied too, and others are removed; the
     * default.
     */
    AWZ_LINKS_KEEP_WHERE_TARGET_COPIED = 0,
    /**
     * Every link to a page is removed. Links to web addresses stay.
     */
    AWZ_LINKS_DROP_PAGE_LINKS = 1,
} awz_link_policy;

/**
 * What happens to the layers (optional content groups) of copied pages.
 */
typedef enum awz_layer_policy {
    /**
     * A layer joins the layer of the target with the same name; the default.
     */
    AWZ_LAYERS_MERGE_BY_NAME = 0,
    /**
     * Every copied layer stays a layer of its own, also when a name repeats.
     */
    AWZ_LAYERS_KEEP_SEPARATE = 1,
} awz_layer_policy;

/**
 * What happens to the tags (the structure tree) of copied pages.
 */
typedef enum awz_structure_policy {
    /**
     * The tags are copied, so a tagged file stays tagged; the default.
     */
    AWZ_STRUCTURE_COPY = 0,
    /**
     * The tags are left out.
     */
    AWZ_STRUCTURE_DROP = 1,
} awz_structure_policy;

/**
 * What happens to document-level attachments whose name the target already has.
 */
typedef enum awz_attachment_merge {
    /**
     * The copied file gets a new name; the default.
     */
    AWZ_ATTACHMENTS_RENAME_DUPLICATES = 0,
    /**
     * The file of the target stays and the copy is left out.
     */
    AWZ_ATTACHMENTS_KEEP_EXISTING = 1,
    /**
     * The copy replaces the file of the target.
     */
    AWZ_ATTACHMENTS_REPLACE_EXISTING = 2,
    /**
     * No attachments are copied.
     */
    AWZ_ATTACHMENTS_DROP = 3,
} awz_attachment_merge;

/**
 * A preset for an attachment: it gives the file name, the MIME type, the relationship and the rules
 * of a kind of file.
 */
typedef enum awz_attachment_preset {
    /**
     * No preset: a plain file.
     */
    AWZ_ATTACHMENT_PRESET_NONE = 0,
    /**
     * An archived e-mail in RFC 5322 format, original.eml unless named (relationship Source).
     */
    AWZ_ATTACHMENT_PRESET_ORIGINAL_EMAIL = 1,
    /**
     * The data behind the document, such as a spreadsheet (relationship Source). It needs a name.
     */
    AWZ_ATTACHMENT_PRESET_SOURCE_DATA = 2,
    /**
     * Evidence that supports the document, such as a signature file (relationship Supplement). It
     * needs a name.
     */
    AWZ_ATTACHMENT_PRESET_SIGNED_EVIDENCE = 3,
    /**
     * The CII XML of an e-invoice, factur-x.xml or xrechnung.xml, for the profile in
     * einvoice_profile.
     */
    AWZ_ATTACHMENT_PRESET_EINVOICE = 4,
} awz_attachment_preset;

/**
 * How an embedded file relates to the content it belongs to (the /AFRelationship of PDF/A-3).
 */
typedef enum awz_relationship {
    /**
     * Unspecified; also the "not set" value.
     */
    AWZ_RELATIONSHIP_UNSPECIFIED = 0,
    /**
     * The original content the PDF was created from, such as a spreadsheet or an e-mail.
     */
    AWZ_RELATIONSHIP_SOURCE = 1,
    /**
     * Data the visible content is derived from, such as the values behind a chart.
     */
    AWZ_RELATIONSHIP_DATA = 2,
    /**
     * An alternative form of the content, such as the XML of an e-invoice.
     */
    AWZ_RELATIONSHIP_ALTERNATIVE = 3,
    /**
     * A supplement to the content, such as a signed evidence file.
     */
    AWZ_RELATIONSHIP_SUPPLEMENT = 4,
    /**
     * An encrypted payload document (PDF 2.0).
     */
    AWZ_RELATIONSHIP_ENCRYPTED_PAYLOAD = 5,
    /**
     * The data of a form, such as an XFDF export of the fields.
     */
    AWZ_RELATIONSHIP_FORM_DATA = 6,
    /**
     * A schema for the content, such as an XSD.
     */
    AWZ_RELATIONSHIP_SCHEMA = 7,
} awz_relationship;

/**
 * The icon of a file attachment annotation on a page.
 */
typedef enum awz_attachment_icon {
    /**
     * A push pin; the default.
     */
    AWZ_ATTACHMENT_ICON_PUSH_PIN = 0,
    /**
     * A paperclip.
     */
    AWZ_ATTACHMENT_ICON_PAPERCLIP = 1,
    /**
     * A small chart.
     */
    AWZ_ATTACHMENT_ICON_GRAPH = 2,
    /**
     * A tag.
     */
    AWZ_ATTACHMENT_ICON_TAG = 3,
} awz_attachment_icon;

/**
 * The fields of awz_attachment_options whose zero is meant; combine them with the | operator.
 */
typedef enum awz_attachment_set {
    /**
     * page holds a value: zero says "the first page".
     */
    AWZ_ATTACHMENT_SET_PAGE = 1,
} awz_attachment_set;

/**
 * The preset of awz_optimize_options: the steps that run and the values of the image steps.
 */
typedef enum awz_optimize_preset {
    /**
     * Every step but removing the metadata; images above 450 dpi resampled to 300 dpi, photos as
     * JPEG at quality 85. The same as the print preset; the default.
     */
    AWZ_OPTIMIZE_PRESET_DEFAULT = 0,
    /**
     * The lossless steps only: no step changes image pixels.
     */
    AWZ_OPTIMIZE_PRESET_LOSSLESS = 1,
    /**
     * As the default, with images above 225 dpi resampled to 150 dpi and photos as JPEG at quality
     * 75.
     */
    AWZ_OPTIMIZE_PRESET_SCREEN = 2,
    /**
     * Every step, with images above 144 dpi resampled to 96 dpi, photos as JPEG at quality 60 and
     * the metadata removed.
     */
    AWZ_OPTIMIZE_PRESET_SMALLEST = 3,
} awz_optimize_preset;

/**
 * The steps of awz_document_optimize_with, as bits: combine them with the | operator in steps_on
 * and steps_off.
 */
typedef enum awz_optimize_step {
    /**
     * Removes objects that no page, outline or form refers to. Lossless.
     */
    AWZ_OPTIMIZE_STEP_REMOVE_UNUSED_OBJECTS = 1,
    /**
     * Packs objects into compressed object streams. Lossless. Skipped for PDF/A-1 and for PDF/X
     * based on PDF 1.3 or 1.4.
     */
    AWZ_OPTIMIZE_STEP_OBJECT_STREAMS = 2,
    /**
     * Stores streams that are not compressed, or poorly compressed, with the best Flate level.
     * Lossless.
     */
    AWZ_OPTIMIZE_STEP_RECOMPRESS_STREAMS = 4,
    /**
     * Stores identical streams (images, font programs, ICC profiles, forms) once. Lossless.
     */
    AWZ_OPTIMIZE_STEP_REMOVE_DUPLICATES = 8,
    /**
     * Merges the subsets of one font program into one subset. Lossless.
     */
    AWZ_OPTIMIZE_STEP_MERGE_FONT_SUBSETS = 16,
    /**
     * Removes the page thumbnails; viewers draw their own. Lossless.
     */
    AWZ_OPTIMIZE_STEP_REMOVE_THUMBNAILS = 32,
    /**
     * Crops each image to the area that is visible on the page. Changes image pixels.
     */
    AWZ_OPTIMIZE_STEP_CROP_IMAGES = 64,
    /**
     * Resamples images whose resolution at their printed size is above the threshold. Changes image
     * pixels.
     */
    AWZ_OPTIMIZE_STEP_RESAMPLE_IMAGES = 128,
    /**
     * Stores photos as baseline JPEG. Changes image pixels.
     */
    AWZ_OPTIMIZE_STEP_JPEG_IMAGES = 256,
    /**
     * Removes the document XMP metadata and private application data. Never done on a PDF/A, PDF/UA
     * or PDF/X file.
     */
    AWZ_OPTIMIZE_STEP_REMOVE_METADATA = 512,
} awz_optimize_step;

/**
 * What someone who opens an encrypted file with the user password may do; combine the values with
 * the | operator.
 */
typedef enum awz_permission {
    /**
     * Print the document, at low resolution unless AWZ_PERMISSION_PRINT_HIGH_QUALITY is also set.
     */
    AWZ_PERMISSION_PRINT = 4,
    /**
     * Change the content in ways that the other permissions do not cover.
     */
    AWZ_PERMISSION_MODIFY = 8,
    /**
     * Copy or extract text and graphics.
     */
    AWZ_PERMISSION_COPY = 16,
    /**
     * Add or change comments, and fill in form fields.
     */
    AWZ_PERMISSION_ANNOTATE = 32,
    /**
     * Fill in existing form fields, including signature fields, also without
     * AWZ_PERMISSION_ANNOTATE.
     */
    AWZ_PERMISSION_FILL_FORMS = 256,
    /**
     * Extract text and graphics for accessibility, for example for a screen reader.
     */
    AWZ_PERMISSION_COPY_FOR_ACCESSIBILITY = 512,
    /**
     * Insert, rotate and delete pages, and make bookmarks and thumbnails, also without
     * AWZ_PERMISSION_MODIFY.
     */
    AWZ_PERMISSION_ASSEMBLE = 1024,
    /**
     * Print at full quality.
     */
    AWZ_PERMISSION_PRINT_HIGH_QUALITY = 2048,
    /**
     * Every permission.
     */
    AWZ_PERMISSION_ALL = 3900,
} awz_permission;

/**
 * The fields of awz_encryption_options whose zero is meant; combine them with the | operator.
 */
typedef enum awz_encryption_set {
    /**
     * permissions holds a value: zero says "view only".
     */
    AWZ_ENCRYPTION_SET_PERMISSIONS = 1,
} awz_encryption_set;

/**
 * The PAdES baseline level of a new signature (ETSI EN 319 142-1).
 */
typedef enum awz_pades_level {
    /**
     * B-B: the signature with the signing certificate; the default. It needs no network.
     */
    AWZ_PADES_BASELINE_B = 0,
    /**
     * B-T: B-B with a time-stamp from timestamp_url, which proves when the signature existed.
     */
    AWZ_PADES_BASELINE_T = 1,
    /**
     * B-LT: B-T with the certificates and revocation data, fetched over the network, that a later
     * check needs.
     */
    AWZ_PADES_BASELINE_LT = 2,
    /**
     * B-LTA: B-LT with a document time-stamp over everything, so the check still works when
     * algorithms age.
     */
    AWZ_PADES_BASELINE_LTA = 3,
} awz_pades_level;

/**
 * Whether a new signature certifies the document, and which changes it then allows after it.
 */
typedef enum awz_certification {
    /**
     * An approval signature, which certifies nothing; the default.
     */
    AWZ_CERTIFY_NONE = 0,
    /**
     * A certification signature that allows no changes, only validation data and document
     * time-stamps.
     */
    AWZ_CERTIFY_NO_CHANGES = 1,
    /**
     * A certification signature that allows form filling and more signatures.
     */
    AWZ_CERTIFY_FORM_FILLING = 2,
    /**
     * A certification signature that allows form filling, more signatures and comments.
     */
    AWZ_CERTIFY_FORM_FILLING_AND_ANNOTATIONS = 3,
} awz_certification;

/**
 * How the file key is wrapped for each RSA recipient of a file encrypted for certificate holders.
 */
typedef enum awz_key_transport {
    /**
     * RSA with PKCS #1 v1.5 padding; the default, because it is what PDF viewers expect.
     */
    AWZ_KEY_TRANSPORT_RSA_PKCS1 = 0,
    /**
     * RSAES-OAEP with SHA-256 (RFC 8017). Stronger padding; check that the viewer of each recipient
     * supports it.
     */
    AWZ_KEY_TRANSPORT_RSA_OAEP_SHA256 = 1,
} awz_key_transport;

/**
 * The fields of awz_recipient whose zero is meant; combine them with the | operator.
 */
typedef enum awz_recipient_set {
    /**
     * permissions holds a value: zero says "view only".
     */
    AWZ_RECIPIENT_SET_PERMISSIONS = 1,
} awz_recipient_set;

/**
 * The hash algorithm of a batch signature: it hashes the document and the signed attributes.
 */
typedef enum awz_hash_algorithm {
    /**
     * SHA-256; the default. Each hash is 32 bytes.
     */
    AWZ_HASH_SHA256 = 0,
    /**
     * SHA-384. Each hash is 48 bytes.
     */
    AWZ_HASH_SHA384 = 1,
    /**
     * SHA-512. Each hash is 64 bytes.
     */
    AWZ_HASH_SHA512 = 2,
} awz_hash_algorithm;

/**
 * The fields of awz_template_options whose zero is meant; combine them with the | operator.
 */
typedef enum awz_template_set {
    /**
     * max_data_uri_bytes holds a value: zero refuses every data URI that holds data.
     */
    AWZ_TEMPLATE_SET_MAX_DATA_URI_BYTES = 1,
} awz_template_set;

/**
 * A signature policy that an XAdES-EPES signature names, for awz_ades_options.policy and
 * awz_ades_verify_options.known_policies. Zero and NULL leave a field unset.
 */
typedef struct awz_signature_policy {
    /**
     * The size of this struct: set it to sizeof(awz_signature_policy) in every entry.
     */
    size_t size;
    /**
     * The policy identifier, a URI or urn:oid: value, NUL-terminated UTF-8. Required.
     */
    const char* identifier;
    /**
     * The hash algorithm of digest: SHA1, SHA256, SHA384 or SHA512, NUL-terminated. Required.
     */
    const char* digest_algorithm;
    /**
     * The hash of the policy document. Required.
     */
    const uint8_t* digest;
    /**
     * The number of bytes of digest.
     */
    size_t digest_length;
    /**
     * A description written next to the identifier, NUL-terminated UTF-8; none when unset.
     */
    const char* description;
} awz_signature_policy;

/**
 * The settings of an XAdES or CAdES signature that awz_signature_options does not carry. Zero and
 * NULL leave a field unset; NULL in place of the struct sets nothing.
 */
typedef struct awz_ades_options {
    /**
     * The size of this struct: set it to sizeof(awz_ades_options).
     */
    size_t size;
    /**
     * Where an XML signature goes; AWZ_XADES_GENERIC when unset. Only for XML signatures.
     */
    awz_xades_profile profile;
    /**
     * Non-zero to leave the content outside the CMS signature (a detached .p7s file); zero puts the
     * content inside it (a .p7m file). Only for CMS signatures.
     */
    int32_t detached;
    /**
     * The role the signer claims, such as emisor, receptor or tercero for Facturae, NUL-terminated
     * UTF-8; none when unset, emisor for AWZ_XADES_FACTURAE. Only for XML signatures.
     */
    const char* claimed_role;
    /**
     * The Id of the ds:Signature element, an XML name without a colon, NUL-terminated UTF-8. When
     * unset, it is derived from the document, the certificate and the signing time, so the same
     * input gives the same bytes with an RSA key. Only for XML signatures.
     */
    const char* signature_id;
    /**
     * The signature policy that makes an XML signature XAdES-EPES; when unset, the profile decides:
     * AWZ_XADES_FACTURAE names the Facturae 3.1 policy, the other profiles name none. Only for XML
     * signatures.
     */
    const awz_signature_policy* policy;
} awz_ades_options;

/**
 * A certificate to trust with the jurisdiction it issues qualified certificates in, for
 * awz_ades_verify_options.trust_anchors. Zero and NULL leave a field unset.
 */
typedef struct awz_trust_anchor {
    /**
     * The size of this struct: set it to sizeof(awz_trust_anchor) in every entry.
     */
    size_t size;
    /**
     * The anchor: a root or an issuing CA, as PEM (several certificates one after another give one
     * anchor each) or one certificate as DER. A chain ends at it; it does not have to be
     * self-signed.
     */
    const uint8_t* certificate;
    /**
     * The number of bytes of certificate.
     */
    size_t certificate_length;
    /**
     * The jurisdiction, such as an ISO 3166-1 country code (ES, IT, MA) or EU, NUL-terminated
     * UTF-8. Required.
     */
    const char* jurisdiction;
    /**
     * Non-zero for an anchor for trust only: it does not issue qualified certificates in its
     * jurisdiction.
     */
    int32_t trust_only;
    /**
     * Non-zero to count a certificate as qualified under this anchor only when it also carries the
     * EU qualified-certificate statement of ETSI EN 319 412-5.
     */
    int32_t requires_qc_statement;
    /**
     * The name of the trust service or CA, for reports, NUL-terminated UTF-8; none when unset.
     */
    const char* name;
    /**
     * The service type URI of ETSI TS 119 612, such as http://uri.etsi.org/TrstSvc/Svctype/CA/QC,
     * NUL-terminated UTF-8. A CA/QC anchor counts only for signer certificates and a TSA/QTST
     * anchor only for time-stamping authorities; an anchor without a type counts for both.
     */
    const char* service_type;
} awz_trust_anchor;

/**
 * A trusted list of ETSI TS 119 612, such as a national list of an EU member state, for
 * awz_ades_verify_options.trusted_lists. Its qualified CAs and time-stamping services become trust
 * anchors in the list's territory. Zero and NULL leave a field unset.
 */
typedef struct awz_trusted_list {
    /**
     * The size of this struct: set it to sizeof(awz_trusted_list) in every entry.
     */
    size_t size;
    /**
     * The XML of the list. The library fetches nothing: download the list yourself.
     */
    const uint8_t* xml;
    /**
     * The number of bytes of xml.
     */
    size_t xml_length;
    /**
     * The certificates the list must be signed with, as PEM one after another or one certificate as
     * DER; when unset, the signature of the list is not checked. Use that only for a list from a
     * source you trust.
     */
    const uint8_t* signing_certificates;
    /**
     * The number of bytes of signing_certificates.
     */
    size_t signing_certificates_length;
} awz_trusted_list;

/**
 * How to check XAdES and CAdES signatures. Zero and NULL leave a field unset.
 */
typedef struct awz_ades_verify_options {
    /**
     * The size of this struct: set it to sizeof(awz_ades_verify_options).
     */
    size_t size;
    /**
     * Roots to trust without a jurisdiction, as PEM one after another or one certificate as DER.
     * Without roots, anchors and lists, the system's roots are used; with any of them, only they
     * are trusted.
     */
    const uint8_t* trusted_roots;
    /**
     * The number of bytes of trusted_roots.
     */
    size_t trusted_roots_length;
    /**
     * The trust anchors with their jurisdiction: an array of trust_anchor_count entries.
     */
    const awz_trust_anchor* trust_anchors;
    /**
     * The number of entries in trust_anchors, up to 1024.
     */
    size_t trust_anchor_count;
    /**
     * The trusted lists whose services are trusted: an array of trusted_list_count entries.
     */
    const awz_trusted_list* trusted_lists;
    /**
     * The number of entries in trusted_lists, up to 64.
     */
    size_t trusted_list_count;
    /**
     * The time to check the certificates at, in ISO 8601 with an offset; the time of a valid
     * time-stamp, or now, when unset.
     */
    const char* validation_time;
    /**
     * Non-zero to skip the check of the certificate chains; trust is then not_checked.
     */
    int32_t skip_chain;
    /**
     * Non-zero to let the chain check download missing issuer certificates from the URLs in the
     * certificates of the file; off by default, since the file chooses those URLs.
     */
    int32_t allow_certificate_downloads;
    /**
     * Non-zero to refuse signatures that use weak algorithms (SHA-1, short RSA or EC keys); their
     * integrity is then unsupported.
     */
    int32_t reject_weak_algorithms;
    /**
     * Non-zero to require that the signer's certificate carries the EU qualified-certificate
     * statement of ETSI EN 319 412-5.
     */
    int32_t require_qualified_certificate;
    /**
     * The content of a detached CMS signature (a .p7s file), for awz_p7m_signatures; unset for a
     * .p7m file, which holds its content. Not for XML signatures.
     */
    const uint8_t* detached_content;
    /**
     * The number of bytes of detached_content.
     */
    size_t detached_content_length;
    /**
     * The certificate policy OIDs the signer's certificate must name at least one of, separated by
     * spaces or commas, NUL-terminated; none when unset.
     */
    const char* required_certificate_policies;
    /**
     * Further certificates to build chains with, such as intermediates the signature does not
     * embed, as PEM one after another or one certificate as DER. They are not trusted.
     */
    const uint8_t* extra_certificates;
    /**
     * The number of bytes of extra_certificates.
     */
    size_t extra_certificates_length;
    /**
     * The most signatures checked in one document, up to 1024; 16 when unset. Further ones are
     * reported as unsupported with a Limit diagnostic.
     */
    int32_t max_signatures;
    /**
     * The signature policies whose hash is checked: an array of known_policy_count entries. They
     * replace the default, the Facturae 3.1 policy; name it again to keep it.
     */
    const awz_signature_policy* known_policies;
    /**
     * The number of entries in known_policies, up to 64.
     */
    size_t known_policy_count;
} awz_ades_verify_options;

/**
 * The document information shown by viewers. NULL leaves a field unset.
 */
typedef struct awz_builder_info {
    /**
     * The size of this struct: set it to sizeof(awz_builder_info).
     */
    size_t size;
    /**
     * The title.
     */
    const char* title;
    /**
     * The author.
     */
    const char* author;
    /**
     * The subject.
     */
    const char* subject;
    /**
     * Keywords, separated by commas.
     */
    const char* keywords;
    /**
     * The application that made the document.
     */
    const char* creator;
    /**
     * The language as a BCP 47 tag, such as de-DE.
     */
    const char* lang;
} awz_builder_info;

/**
 * A text style. Zero and NULL leave a field unset, unless set names the field. A piece of a
 * paragraph takes no line height, alignment or spacing; a base style takes no alignment or spacing.
 */
typedef struct awz_text_style {
    /**
     * The size of this struct: set it to sizeof(awz_text_style).
     */
    size_t size;
    /**
     * Says which fields are set although they are zero: AWZ_STYLE_SET_* values combined with |.
     */
    uint32_t set;
    /**
     * The font family: Helvetica, Times, Courier or a registered family.
     */
    const char* font;
    /**
     * The font size in points.
     */
    double font_size;
    /**
     * The text colour as #RRGGBB.
     */
    const char* color;
    /**
     * The line height as a multiple of the font size.
     */
    double line_height;
    /**
     * Non-zero for bold.
     */
    int32_t bold;
    /**
     * Non-zero for italic.
     */
    int32_t italic;
    /**
     * Non-zero for underlined text.
     */
    int32_t underline;
    /**
     * Non-zero for struck-through text.
     */
    int32_t strike;
    /**
     * The horizontal alignment of a paragraph or heading.
     */
    awz_align align;
    /**
     * The space above a paragraph or heading in points.
     */
    double space_before;
    /**
     * The space below a paragraph or heading in points.
     */
    double space_after;
} awz_text_style;

/**
 * The options of an image or SVG drawing. Zero and NULL leave a field unset, unless set names the
 * field.
 */
typedef struct awz_image_options {
    /**
     * The size of this struct: set it to sizeof(awz_image_options).
     */
    size_t size;
    /**
     * Says which fields are set although they are zero: AWZ_IMAGE_SET_* values combined with |.
     */
    uint32_t set;
    /**
     * The width in points; from the height or the natural size when unset.
     */
    double width;
    /**
     * The height in points; from the width or the natural size when unset.
     */
    double height;
    /**
     * The position in the column.
     */
    awz_align align;
    /**
     * The text that describes the picture for screen readers; an empty string marks it as
     * decoration.
     */
    const char* alt;
} awz_image_options;

/**
 * The options of a table cell or row cell. Zero and NULL leave a field unset, unless set names the
 * field.
 */
typedef struct awz_cell_options {
    /**
     * The size of this struct: set it to sizeof(awz_cell_options).
     */
    size_t size;
    /**
     * Says which fields are set although they are zero: AWZ_CELL_SET_* values combined with |.
     */
    uint32_t set;
    /**
     * The number of columns the cell covers; 1 when unset.
     */
    int32_t span;
    /**
     * The number of rows the cell covers; 1 when unset.
     */
    int32_t row_span;
    /**
     * The horizontal alignment.
     */
    awz_align align;
    /**
     * The vertical alignment.
     */
    awz_valign vertical;
    /**
     * The background colour as #RRGGBB.
     */
    const char* fill;
    /**
     * Non-zero for bold text. Only for cells with text: a cell that holds a column refuses it.
     */
    int32_t bold;
    /**
     * The font size in points. Only for cells with text: a cell that holds a column refuses it.
     */
    double font_size;
    /**
     * The text colour as #RRGGBB. Only for cells with text: a cell that holds a column refuses it.
     */
    const char* color;
} awz_cell_options;

/**
 * The box drawn around a column. Zero and NULL leave a field unset, unless set names the field.
 */
typedef struct awz_box_options {
    /**
     * The size of this struct: set it to sizeof(awz_box_options).
     */
    size_t size;
    /**
     * Says which fields are set although they are zero: AWZ_BOX_SET_* values combined with |.
     */
    uint32_t set;
    /**
     * The space between the edge of the box and its content, in points, on all four sides; 0 when
     * unset.
     */
    double padding;
    /**
     * The background colour as #RRGGBB.
     */
    const char* fill;
    /**
     * The border colour as #RRGGBB.
     */
    const char* stroke;
    /**
     * The border width in points; 0.5 when unset. A zero with its set bit draws no border, even
     * with a border colour.
     */
    double stroke_width;
    /**
     * The corner radius in points.
     */
    double radius;
    /**
     * The space above the box in points.
     */
    double space_before;
    /**
     * The space below the box in points.
     */
    double space_after;
} awz_box_options;

/**
 * Says which face of a family a font file holds. Zero leaves a field unset.
 */
typedef struct awz_font_options {
    /**
     * The size of this struct: set it to sizeof(awz_font_options).
     */
    size_t size;
    /**
     * Non-zero when this is the bold face of the family.
     */
    int32_t bold;
    /**
     * Non-zero when this is the italic face of the family.
     */
    int32_t italic;
    /**
     * The face to read from a font collection (.ttc); 0 for the first.
     */
    int32_t face_index;
    /**
     * Reserved; must be 0. A later field takes its place.
     */
    int32_t reserved;
} awz_font_options;

/**
 * The options of a page run. Zero leaves a field unset, unless set names the field.
 */
typedef struct awz_page_options {
    /**
     * The size of this struct: set it to sizeof(awz_page_options).
     */
    size_t size;
    /**
     * Says which fields are set although they are zero: AWZ_PAGE_SET_* values combined with |.
     */
    uint32_t set;
    /**
     * The width in points, up to 14400. With height, it replaces the standard size.
     */
    double width;
    /**
     * The height in points, up to 14400. With width, it replaces the standard size.
     */
    double height;
    /**
     * Non-zero for landscape.
     */
    int32_t landscape;
    /**
     * The top margin in points. A value in any margin field sets all four.
     */
    double margin_top;
    /**
     * The right margin in points.
     */
    double margin_right;
    /**
     * The bottom margin in points.
     */
    double margin_bottom;
    /**
     * The left margin in points.
     */
    double margin_left;
} awz_page_options;

/**
 * The options of a row. Zero and NULL leave a field unset, unless set names the field.
 */
typedef struct awz_row_options {
    /**
     * The size of this struct: set it to sizeof(awz_row_options).
     */
    size_t size;
    /**
     * Says which fields are set although they are zero: AWZ_ROW_SET_* values combined with |.
     */
    uint32_t set;
    /**
     * The widths of the cells, as for awz_row_set_tracks.
     */
    const char* tracks;
    /**
     * The gap between the cells in points.
     */
    double gap;
} awz_row_options;

/**
 * The options of a table. Zero and NULL leave a field unset, unless set names the field.
 */
typedef struct awz_table_options {
    /**
     * The size of this struct: set it to sizeof(awz_table_options).
     */
    size_t size;
    /**
     * Says which fields are set although they are zero: AWZ_TABLE_SET_* values combined with |.
     */
    uint32_t set;
    /**
     * The widths of the columns, as for awz_table_set_tracks.
     */
    const char* tracks;
    /**
     * One alignment per column: an array as long as the table has columns. AWZ_ALIGN_DEFAULT leaves
     * a column as it is.
     */
    const awz_align* column_align;
    /**
     * The lines: AWZ_LINES_* values combined with |.
     */
    int32_t lines;
    /**
     * The colour of the lines as #RRGGBB. It needs lines.
     */
    const char* line_color;
    /**
     * The width of the lines in points. It needs lines.
     */
    double line_width;
    /**
     * The cell padding left and right in points. A value in either padding field sets both.
     */
    double padding_horizontal;
    /**
     * The cell padding above and below in points.
     */
    double padding_vertical;
    /**
     * The colour of every other body row as #RRGGBB.
     */
    const char* zebra;
    /**
     * The space above the table in points.
     */
    double space_before;
    /**
     * The space below the table in points.
     */
    double space_after;
    /**
     * The number of head rows. They repeat on every page the table runs over.
     */
    int32_t head;
    /**
     * The number of foot rows.
     */
    int32_t foot;
} awz_table_options;

/**
 * The options of flowing columns. Zero and NULL leave a field unset, unless set names the field.
 */
typedef struct awz_columns_options {
    /**
     * The size of this struct: set it to sizeof(awz_columns_options).
     */
    size_t size;
    /**
     * Says which fields are set although they are zero: AWZ_COLUMNS_SET_* values combined with |.
     */
    uint32_t set;
    /**
     * The space between two columns in points; 12 when unset.
     */
    double gap;
    /**
     * Non-zero to fill the columns of the last page one after the other; zero makes them equally
     * long.
     */
    int32_t fill_in_order;
    /**
     * The colour of a rule in the middle of the gap between columns that hold content, as #RRGGBB,
     * NUL-terminated; no rule when unset.
     */
    const char* rule_color;
    /**
     * The width of the rule in points; 0.5 when unset.
     */
    double rule_width;
    /**
     * How the rule is drawn; AWZ_BORDER_SOLID when unset.
     */
    awz_border_style rule_style;
    /**
     * Non-zero to spread the lines of a full column to fill its height, as in newspapers; the last
     * column of the run is not spread.
     */
    int32_t vertical_justify;
} awz_columns_options;

/**
 * The options of a list. Zero leaves a field unset, unless set names the field.
 */
typedef struct awz_list_options {
    /**
     * The size of this struct: set it to sizeof(awz_list_options).
     */
    size_t size;
    /**
     * Says which fields are set although they are zero: AWZ_LIST_SET_* values combined with |.
     */
    uint32_t set;
    /**
     * The number of the first item of a numbered list; 1 when unset.
     */
    int32_t start;
    /**
     * The indent in points; 18 when unset.
     */
    double indent;
} awz_list_options;

/**
 * A font that replaces a font of the file by name, for awz_conformance_options.fonts. Zero and NULL
 * leave a field unset.
 */
typedef struct awz_font_replacement {
    /**
     * The size of this struct: set it to sizeof(awz_font_replacement) in every entry.
     */
    size_t size;
    /**
     * The font name in the file, such as Helvetica or Arial,Bold, without a subset prefix such as
     * ABCDEF+. Names compare case-insensitively, and each name may appear once.
     */
    const char* name;
    /**
     * A TrueType or OpenType font file. The library copies it.
     */
    const uint8_t* font;
    /**
     * The number of bytes of font.
     */
    size_t font_length;
} awz_font_replacement;

/**
 * A property to write into the XMP metadata, for awz_conformance_options.xmp_properties. Zero and
 * NULL leave a field unset.
 */
typedef struct awz_xmp_property {
    /**
     * The size of this struct: set it to sizeof(awz_xmp_property) in every entry.
     */
    size_t size;
    /**
     * The namespace of the schema, such as urn:factur-x:pdfa:CrossIndustryDocument:invoice:1p0#.
     * Each namespace takes one prefix. The namespaces the PDF/A writer uses itself (Dublin Core,
     * XMP basic, Adobe PDF, the PDF/A and PDF/UA identification and extension schemas, RDF and
     * x:xmpmeta) are refused with AWZ_ERROR_INVALID_ARGUMENT: set the title, author and other
     * document values through the document information, which the writer keeps in step with the XMP
     * metadata.
     */
    const char* namespace_uri;
    /**
     * The prefix of the namespace, such as fx: ASCII letters, digits, _, - and ., starting with a
     * letter or _, and not starting with xml. The prefixes the PDF/A writer binds itself are
     * refused with AWZ_ERROR_INVALID_ARGUMENT: x, rdf, dc, xmp, pdf, pdfaid, pdfuaid,
     * pdfaExtension, pdfaSchema, pdfaProperty, pdfaType and pdfaField.
     */
    const char* prefix;
    /**
     * The property name, such as DocumentFileName, with the characters a prefix may have. Each name
     * may appear once per namespace.
     */
    const char* name;
    /**
     * The text value; NULL for an empty value.
     */
    const char* value;
} awz_xmp_property;

/**
 * The standards a file must meet, and what the library may use to meet them. Zero and NULL leave a
 * field unset.
 */
typedef struct awz_conformance_options {
    /**
     * The size of this struct: set it to sizeof(awz_conformance_options).
     */
    size_t size;
    /**
     * The PDF/A level, such as PDF/A-2b, PDF/A-3a or PDF/A-4; NULL for no PDF/A.
     */
    const char* pdfa;
    /**
     * The PDF/UA part, PDF/UA-1 or PDF/UA-2; NULL for no PDF/UA. PDF/UA-2 needs PDF/A-4 or no
     * PDF/A.
     */
    const char* pdfua;
    /**
     * A TrueType or OpenType font file. The library embeds it in place of every font the file does
     * not embed. The library copies it.
     */
    const uint8_t* fallback_font;
    /**
     * The number of bytes of fallback_font.
     */
    size_t fallback_font_length;
    /**
     * For PDF/UA: the language as a BCP 47 tag, such as en-GB, when the file has none.
     */
    const char* language;
    /**
     * For PDF/UA and PDF/X: the title, when the file has none.
     */
    const char* title;
    /**
     * Non-zero to remove attached files the PDF/A level does not allow, such as any file in
     * PDF/A-1.
     */
    int32_t remove_forbidden_attachments;
    /**
     * Non-zero to return the file also when it does not meet the standards, with the failures in
     * the report; zero to fail with AWZ_ERROR_CONFORMANCE.
     */
    int32_t report_only;
    /**
     * Fonts by name: an array of font_count replacements, NULL for none. Each one embeds its font
     * in place of the font of that name, embedded or not. The library copies the fonts. Fonts the
     * array does not name, and the file does not embed, use fallback_font.
     */
    const awz_font_replacement* fonts;
    /**
     * The number of entries in fonts, at most 4096.
     */
    size_t font_count;
    /**
     * The PDF/X part, PDF/X-4, or the PDF/VT part, PDF/VT-1; NULL for neither. PDF/VT-1 is PDF/X-4
     * with one document part over every page, as for one record. PDF/X-4 is PDF 1.6, so it cannot
     * be combined with PDF/A-4 or PDF/UA-2. It needs a printer profile: output_profile, or one the
     * file has.
     */
    const char* pdfx;
    /**
     * An ICC profile for the output intent. For PDF/X: the output device (prtr) profile of the
     * printing condition, such as the CMYK profile the print shop names. For PDF/A: the profile in
     * place of the built-in sRGB profile. With both, the two output intents share it. The library
     * copies it.
     */
    const uint8_t* output_profile;
    /**
     * The number of bytes of output_profile.
     */
    size_t output_profile_length;
    /**
     * The output condition identifier written with output_profile, such as FOGRA39; NULL keeps the
     * existing one or writes Custom.
     */
    const char* output_condition_identifier;
    /**
     * For PDF/X: a description of the printing condition, such as Offset printing, coated paper;
     * NULL for none.
     */
    const char* output_condition;
    /**
     * Non-zero to embed fonts whose licence restricts embedding anyway; zero leaves them out as the
     * font licence asks. Set it only when you hold the right to embed those fonts.
     */
    int32_t ignore_font_embedding_restrictions;
    /**
     * The modification date written to the document information and the XMP metadata, in ISO 8601
     * with an offset, such as 2026-11-03T10:00:00+01:00; NULL keeps the existing date, so the same
     * input gives the same output. It needs pdfa or pdfx, or an e-invoice.
     */
    const char* modification_date;
    /**
     * Properties to write into the XMP metadata: an array of xmp_property_count entries, NULL for
     * none. They replace existing properties of the same name. For PDF/A-1 to PDF/A-3, a namespace
     * PDF/A does not predefine gets a PDF/A extension schema, and its existing properties that the
     * array does not name are dropped. They need pdfa, or an e-invoice.
     */
    const awz_xmp_property* xmp_properties;
    /**
     * The number of entries in xmp_properties, at most 4096.
     */
    size_t xmp_property_count;
} awz_conformance_options;

/**
 * How to check a document with awz_document_validate_with_options. Zero leaves a field unset.
 */
typedef struct awz_validate_options {
    /**
     * The size of this struct: set it to sizeof(awz_validate_options).
     */
    size_t size;
    /**
     * Non-zero to report the recommendations of the standards too, with the severity
     * "recommendation". They never make the document fail: valid counts the requirements only.
     */
    int32_t recommendations;
    /**
     * Reserved; set it to zero. It keeps the struct free of tail padding, so a later field can
     * follow.
     */
    int32_t reserved;
} awz_validate_options;

/**
 * How a canvas paints the path built since the last paint. Zero and NULL leave a field unset,
 * unless set names the field.
 */
typedef struct awz_paint {
    /**
     * The size of this struct: set it to sizeof(awz_paint).
     */
    size_t size;
    /**
     * Says which fields are set although they are zero: AWZ_PAINT_SET_* values combined with |.
     */
    uint32_t set;
    /**
     * The fill colour as #RRGGBB, or the first colour of a gradient; NULL for no fill.
     */
    const char* fill;
    /**
     * The last colour of a gradient as #RRGGBB. It needs fill and a gradient other than
     * AWZ_GRADIENT_NONE.
     */
    const char* fill_to;
    /**
     * The kind of gradient; AWZ_GRADIENT_NONE fills with fill alone.
     */
    awz_gradient gradient;
    /**
     * The direction of a linear gradient in degrees, counter-clockwise from left to right; 90 runs
     * from bottom to top.
     */
    double gradient_angle;
    /**
     * The line colour as #RRGGBB; NULL for no line.
     */
    const char* stroke;
    /**
     * The line width in points; 1 when unset. It needs stroke.
     */
    double stroke_width;
    /**
     * Non-zero to fill with the even-odd rule, so that an inner shape cuts a hole; 0 for the
     * non-zero rule.
     */
    int32_t even_odd;
    /**
     * The opacity of the fill and the line, from 0 to 1; 1 when unset.
     */
    double opacity;
} awz_paint;

/**
 * The options of a chart. Zero and NULL leave a field unset, unless set names the field.
 */
typedef struct awz_chart_options {
    /**
     * The size of this struct: set it to sizeof(awz_chart_options).
     */
    size_t size;
    /**
     * Says which fields are set although they are zero: AWZ_CHART_SET_* values combined with |.
     */
    uint32_t set;
    /**
     * The title above the chart, UTF-8; NULL for none.
     */
    const char* title;
    /**
     * The description of the chart in a tagged document, UTF-8; NULL to describe it from its title,
     * kind and data.
     */
    const char* alt;
    /**
     * Non-zero to add a table with the data below the chart, for readers who cannot see the chart.
     */
    int32_t data_table;
    /**
     * The lower end of the value axis; from the data when unset.
     */
    double value_min;
    /**
     * The upper end of the value axis; from the data when unset.
     */
    double value_max;
} awz_chart_options;

/**
 * The options of a table of contents. Zero and NULL leave a field unset, unless set names the
 * field.
 */
typedef struct awz_toc_options {
    /**
     * The size of this struct: set it to sizeof(awz_toc_options).
     */
    size_t size;
    /**
     * Says which fields are set although they are zero: AWZ_TOC_SET_* values combined with |.
     */
    uint32_t set;
    /**
     * The deepest heading level listed, 1 to 6; 3 when unset.
     */
    int32_t depth;
    /**
     * The title above the entries, UTF-8; NULL for the default title.
     */
    const char* title;
    /**
     * Non-zero for a dotted line from each entry to its page number; on when unset.
     */
    int32_t leaders;
    /**
     * Non-zero to make each entry a link to its heading; on when unset.
     */
    int32_t links;
} awz_toc_options;

/**
 * The look and place of a text stamp, such as a watermark. Zero and NULL leave a field unset,
 * unless set names the field.
 */
typedef struct awz_stamp_options {
    /**
     * The size of this struct: set it to sizeof(awz_stamp_options).
     */
    size_t size;
    /**
     * Says which fields are set although they are zero: AWZ_STAMP_SET_* values combined with |.
     */
    uint32_t set;
    /**
     * Where the stamp sits; AWZ_STAMP_CENTER when unset.
     */
    awz_stamp_position position;
    /**
     * The name of a standard PDF font, such as Helvetica-Bold or Times-Roman; Helvetica when unset.
     */
    const char* font;
    /**
     * The font size in points, up to 1000; 12 when unset.
     */
    double font_size;
    /**
     * The text colour as #RRGGBB; black when unset.
     */
    const char* color;
    /**
     * The opacity, from 0 (invisible) to 1 (opaque); 1 when unset.
     */
    double opacity;
    /**
     * The anticlockwise rotation of the text about its centre, in degrees.
     */
    double rotation;
    /**
     * The distance from the left or right edge in points, for positions at an edge; 36 when unset.
     * A value in either margin field sets both.
     */
    double margin_x;
    /**
     * The distance from the top or bottom edge in points, for positions at an edge; 36 when unset.
     */
    double margin_y;
    /**
     * Non-zero to put the stamp under the page content, as a watermark.
     */
    int32_t behind;
} awz_stamp_options;

/**
 * How pages are copied from another document: form fields, links, layers, tags, annotations,
 * bookmarks and attachments. Zero leaves each field at the default of PdfImportOptions in .NET.
 */
typedef struct awz_import_options {
    /**
     * The size of this struct: set it to sizeof(awz_import_options).
     */
    size_t size;
    /**
     * What happens when a form field name is used twice; AWZ_FIELD_CONFLICT_RENAME when unset.
     */
    awz_field_conflict form_fields;
    /**
     * What happens to links to pages that are not copied; AWZ_LINKS_KEEP_WHERE_TARGET_COPIED when
     * unset.
     */
    awz_link_policy links;
    /**
     * What happens to layers; AWZ_LAYERS_MERGE_BY_NAME when unset.
     */
    awz_layer_policy layers;
    /**
     * What happens to the tags; AWZ_STRUCTURE_COPY when unset.
     */
    awz_structure_policy structure;
    /**
     * What happens to document-level attachments; AWZ_ATTACHMENTS_RENAME_DUPLICATES when unset.
     */
    awz_attachment_merge attachments;
    /**
     * Non-zero to leave out the annotations of the copied pages, such as comments and links.
     */
    int32_t drop_annotations;
    /**
     * Non-zero to copy the fonts and images of each page on their own, not shared with pages copied
     * before.
     */
    int32_t separate_resources;
    /**
     * Non-zero to leave out the bookmarks of the copied pages.
     */
    int32_t drop_bookmarks;
    /**
     * Non-zero to leave out the named destinations of the copied pages.
     */
    int32_t drop_named_destinations;
    /**
     * Must be zero. It keeps the struct free of tail padding, so later fields can follow.
     */
    int32_t reserved;
} awz_import_options;

/**
 * Where an embedded file goes and what kind of file it is. Zero and NULL leave a field unset,
 * unless set names the field. Without a page the file is a document-level attachment.
 */
typedef struct awz_attachment_options {
    /**
     * The size of this struct: set it to sizeof(awz_attachment_options).
     */
    size_t size;
    /**
     * Says which fields are set although they are zero: AWZ_ATTACHMENT_SET_* values combined with
     * |.
     */
    uint32_t set;
    /**
     * The preset; AWZ_ATTACHMENT_PRESET_NONE when unset.
     */
    awz_attachment_preset preset;
    /**
     * The profile for AWZ_ATTACHMENT_PRESET_EINVOICE, which needs one; it must be unset for the
     * other presets. AWZ_EINVOICE_AUTO and AWZ_EINVOICE_PEPPOL are refused.
     */
    awz_einvoice_profile einvoice_profile;
    /**
     * The relationship of a file without a preset; AWZ_RELATIONSHIP_UNSPECIFIED when unset. A
     * preset sets its own, so it must be unset with a preset.
     */
    awz_relationship relationship;
    /**
     * The MIME type, such as text/csv; the preset's type, or a guess from the name, when unset.
     */
    const char* mime_type;
    /**
     * The description viewers show; the preset's description, or none, when unset.
     */
    const char* description;
    /**
     * The portfolio folder of a document-level file, such as 2026/October. Missing folders are
     * created. Not for a file on a page.
     */
    const char* folder;
    /**
     * The zero-based page the file belongs to; set AWZ_ATTACHMENT_SET_PAGE for the first page. The
     * file is then an associated file of the page, or an icon on it when width and height are set.
     */
    int32_t page;
    /**
     * The icon on the page; AWZ_ATTACHMENT_ICON_PUSH_PIN when unset.
     */
    awz_attachment_icon icon;
    /**
     * The left edge of the icon in points, from the left of the page.
     */
    double x;
    /**
     * The bottom edge of the icon in points, from the bottom of the page.
     */
    double y;
    /**
     * The width of the icon in points; with height, it puts the file on the page as an icon.
     * Viewers draw icons about 16 x 20 points.
     */
    double width;
    /**
     * The height of the icon in points.
     */
    double height;
} awz_attachment_options;

/**
 * The options of awz_document_optimize_with, and of the steps that run before the size search of
 * awz_document_shrink_with: a preset, the steps switched on or off over it, and the values of the
 * image steps. Zero and NULL keep the preset, as PdfOptimizeOptions in .NET.
 */
typedef struct awz_optimize_options {
    /**
     * The size of this struct: set it to sizeof(awz_optimize_options).
     */
    size_t size;
    /**
     * The preset the other fields change; AWZ_OPTIMIZE_PRESET_DEFAULT (the print preset) when
     * unset.
     */
    awz_optimize_preset preset;
    /**
     * The steps to run although the preset leaves them out: AWZ_OPTIMIZE_STEP_* values combined
     * with |.
     */
    uint32_t steps_on;
    /**
     * The steps to leave out although the preset runs them: AWZ_OPTIMIZE_STEP_* values combined
     * with |. A step may not be in both.
     */
    uint32_t steps_off;
    /**
     * The JPEG quality of photos, from 1 to 100; 0 keeps the quality of the preset.
     */
    int32_t jpeg_quality;
    /**
     * 1 lets 8-bit images with few colours (screenshots, charts) be stored as JPEG too; 0 keeps
     * their lossless compression.
     */
    int32_t jpeg_for_screenshots;
    /**
     * Must be zero.
     */
    int32_t reserved;
    /**
     * The resolution in pixels per inch that resampled images get; 0 keeps the value of the preset.
     */
    double image_dpi;
    /**
     * The resolution in pixels per inch above which an image is resampled; 0 keeps the value of the
     * preset.
     */
    double image_dpi_threshold;
    /**
     * The resolution in pixels per inch that resampled 1-bit images get; 0 keeps 600.
     */
    double bilevel_dpi;
    /**
     * The resolution in pixels per inch above which a 1-bit image is resampled; 0 keeps 900.
     */
    double bilevel_dpi_threshold;
} awz_optimize_options;

/**
 * How awz_document_shrink_with stores images with fewer pixels. Zero and NULL keep the defaults of
 * PdfShrinkOptions in .NET.
 */
typedef struct awz_shrink_options {
    /**
     * The size of this struct: set it to sizeof(awz_shrink_options).
     */
    size_t size;
    /**
     * The image scales to try, in order, each above 0 and at most 1; 0.75, 0.5, 0.35 and 0.25 when
     * NULL. The library copies them.
     */
    const double* scales;
    /**
     * The number of values in scales, up to 64; 0 when scales is NULL.
     */
    int32_t scale_count;
    /**
     * The smallest width or height in pixels that an image keeps; 32 when unset.
     */
    int32_t minimum_pixels;
    /**
     * The JPEG qualities to try for photos, best first, each from 1 to 100; 80 and 60 when NULL.
     * The library copies them.
     */
    const int32_t* jpeg_qualities;
    /**
     * The number of values in jpeg_qualities, up to 16; 0 when jpeg_qualities is NULL.
     */
    int32_t jpeg_quality_count;
    /**
     * 1 stores every image losslessly, as an empty list of JPEG qualities does in .NET;
     * jpeg_qualities must then be NULL. 0 when unset.
     */
    int32_t lossless;
    /**
     * Where the library writes the JPEG quality photos were stored with, or 0 when no image was
     * stored as JPEG; NULL when not needed.
     */
    int32_t* out_jpeg_quality;
    /**
     * The steps of awz_document_optimize_with that run first, before the search for the size; NULL
     * for the lossless save alone. The search then scales the images of the optimized file.
     */
    const awz_optimize_options* optimize;
    /**
     * Where the library writes the report of the optimize steps as JSON, in the shape of
     * awz_document_optimize_with, or NULL when optimize is NULL; free it with awz_free. NULL when
     * not needed.
     */
    char** out_optimize_report;
} awz_shrink_options;

/**
 * How to open an encrypted file. Zero and NULL leave a field unset.
 */
typedef struct awz_open_options {
    /**
     * The size of this struct: set it to sizeof(awz_open_options).
     */
    size_t size;
    /**
     * The user or the owner password, NUL-terminated UTF-8. NULL tries the empty password, which
     * opens files that only carry permissions.
     */
    const char* password;
    /**
     * A PKCS#12 file (.p12 or .pfx) with a certificate and its private key, for a file encrypted
     * for certificate holders. The library reads it during the call only.
     */
    const uint8_t* pkcs12;
    /**
     * The number of bytes of pkcs12.
     */
    size_t pkcs12_length;
    /**
     * The password of pkcs12, NUL-terminated UTF-8; NULL for none.
     */
    const char* pkcs12_password;
    /**
     * Non-zero to decrypt files with old ciphers (RC4, AES-128 and AES-256 revision 5); zero
     * refuses them with AWZ_ERROR_ENCRYPTION.
     */
    int32_t allow_legacy_encryption;
} awz_open_options;

/**
 * A new AES-256 password encryption. Zero and NULL leave a field unset, unless set names the field.
 */
typedef struct awz_encryption_options {
    /**
     * The size of this struct: set it to sizeof(awz_encryption_options).
     */
    size_t size;
    /**
     * Says which fields are set although they are zero: AWZ_ENCRYPTION_SET_* values combined with
     * |.
     */
    uint32_t set;
    /**
     * The password that opens the file with the permissions, NUL-terminated UTF-8. NULL or empty
     * lets anyone open the file, which then only carries the permissions.
     */
    const char* user_password;
    /**
     * The password that opens the file with every permission, NUL-terminated UTF-8. NULL makes a
     * random one that nobody knows. It must differ from a non-empty user_password.
     */
    const char* owner_password;
    /**
     * What the user password allows: AWZ_PERMISSION_* values combined with |. Every permission when
     * unset.
     */
    uint32_t permissions;
    /**
     * Non-zero to leave the XMP metadata unencrypted, so search tools can read it.
     */
    int32_t plain_metadata;
    /**
     * Non-zero to encrypt only the attached files and leave the document readable. It needs a
     * user_password.
     */
    int32_t attachments_only;
} awz_encryption_options;

/**
 * How to sign: the key, the signature field and what the signature shows. Give the key as a PKCS#12
 * file in memory (pkcs12), as a PKCS#12 file on disk (pkcs12_path), or as a PEM certificate with a
 * PEM private key (certificate and private_key). Zero and NULL leave a field unset.
 */
typedef struct awz_signature_options {
    /**
     * The size of this struct: set it to sizeof(awz_signature_options).
     */
    size_t size;
    /**
     * A PKCS#12 file (.p12 or .pfx) in memory with the certificate and its RSA or ECDSA private
     * key. The library reads it during the call only.
     */
    const uint8_t* pkcs12;
    /**
     * The number of bytes of pkcs12.
     */
    size_t pkcs12_length;
    /**
     * The path of a PKCS#12 file, NUL-terminated UTF-8, in place of pkcs12.
     */
    const char* pkcs12_path;
    /**
     * The password of the PKCS#12 file or of an encrypted PEM private key, NUL-terminated UTF-8;
     * NULL for none.
     */
    const char* password;
    /**
     * The signer's certificate as PEM or DER, in place of a PKCS#12 file. It needs private_key.
     */
    const uint8_t* certificate;
    /**
     * The number of bytes of certificate.
     */
    size_t certificate_length;
    /**
     * The private key of certificate as PEM: PKCS#8, RSA or EC, or an encrypted PKCS#8 key with
     * password. The library reads it during the call only.
     */
    const uint8_t* private_key;
    /**
     * The number of bytes of private_key.
     */
    size_t private_key_length;
    /**
     * The certificates that issued the signer's certificate, as PEM, one after another. The library
     * embeds them. The other certificates of a PKCS#12 file are embedded too.
     */
    const uint8_t* chain;
    /**
     * The number of bytes of chain.
     */
    size_t chain_length;
    /**
     * The name of the signature field, NUL-terminated UTF-8; Signature1 when unset. An empty
     * signature field with this name is signed; otherwise the library adds the field.
     */
    const char* field;
    /**
     * The reason for signing, such as "Approved"; none when unset.
     */
    const char* reason;
    /**
     * Where the signature was made, such as "Hamburg"; none when unset.
     */
    const char* location;
    /**
     * How to reach the signer; none when unset.
     */
    const char* contact_info;
    /**
     * The signer's name; the common name of the certificate when unset.
     */
    const char* signer_name;
    /**
     * The signing time the signature claims, in ISO 8601 with an offset, such as
     * 2026-11-03T10:00:00+01:00; the current time when unset. It is not proof: use a time-stamp for
     * that.
     */
    const char* signing_time;
    /**
     * The zero-based page of a new field.
     */
    int32_t page;
    /**
     * The left edge of a visible signature in points, from the left of the page.
     */
    double left;
    /**
     * The bottom edge in points, from the bottom of the page.
     */
    double bottom;
    /**
     * The right edge in points. An empty rectangle makes an invisible signature.
     */
    double right;
    /**
     * The top edge in points.
     */
    double top;
    /**
     * The text of a visible signature, with {SignerName}, {Date}, {Reason} and {Location} filled
     * in; "Digitally signed by {SignerName}" and the date when unset.
     */
    const char* appearance_text;
    /**
     * The PAdES level; AWZ_PADES_BASELINE_B when unset. The higher levels need timestamp_url.
     */
    awz_pades_level level;
    /**
     * The address of an RFC 3161 time-stamping service, such as http://tsa.example.com,
     * NUL-terminated UTF-8; needed from AWZ_PADES_BASELINE_T on.
     */
    const char* timestamp_url;
    /**
     * Whether the signature certifies the document; AWZ_CERTIFY_NONE, an approval signature, when
     * unset.
     */
    awz_certification certification;
} awz_signature_options;

/**
 * How to check signatures. Zero and NULL leave a field unset.
 */
typedef struct awz_verify_options {
    /**
     * The size of this struct: set it to sizeof(awz_verify_options).
     */
    size_t size;
    /**
     * The root certificates to trust in place of the system's, as PEM one after another, or one
     * certificate as DER; the system's roots when unset.
     */
    const uint8_t* trusted_roots;
    /**
     * The number of bytes of trusted_roots.
     */
    size_t trusted_roots_length;
    /**
     * The time to check the certificates at, in ISO 8601 with an offset; when unset, the time of a
     * trusted time-stamp, or else the current time.
     */
    const char* validation_time;
    /**
     * Non-zero to skip the check of the certificate chains; trust is then not_checked.
     */
    int32_t skip_chain;
    /**
     * Non-zero to let the chain check download missing issuer certificates from the URLs in the
     * certificates of the file; off by default, since the file chooses those URLs.
     */
    int32_t allow_certificate_downloads;
    /**
     * Non-zero to refuse signatures that use weak algorithms (SHA-1, short RSA or EC keys); their
     * integrity is then unsupported.
     */
    int32_t reject_weak_algorithms;
} awz_verify_options;

/**
 * One recipient of a file encrypted for certificate holders, for
 * awz_recipient_encryption_options.recipients. Zero and NULL leave a field unset, unless set names
 * the field.
 */
typedef struct awz_recipient {
    /**
     * The size of this struct: set it to sizeof(awz_recipient) in every entry.
     */
    size_t size;
    /**
     * Says which fields are set although they are zero: AWZ_RECIPIENT_SET_* values combined with |.
     */
    uint32_t set;
    /**
     * What this recipient may do once the file is open: AWZ_PERMISSION_* values combined with |.
     * Every permission when unset.
     */
    uint32_t permissions;
    /**
     * The certificate of the recipient as PEM or DER, with an RSA or EC public key. The private key
     * is not needed. The library reads it during the call only.
     */
    const uint8_t* certificate;
    /**
     * The number of bytes of certificate.
     */
    size_t certificate_length;
} awz_recipient;

/**
 * A new AES-256 encryption for certificate holders. Zero and NULL leave a field unset.
 */
typedef struct awz_recipient_encryption_options {
    /**
     * The size of this struct: set it to sizeof(awz_recipient_encryption_options).
     */
    size_t size;
    /**
     * The recipients: an array of recipient_count entries. Each one opens the file with the private
     * key of its certificate.
     */
    const awz_recipient* recipients;
    /**
     * The number of entries in recipients, from 1 to 1024.
     */
    size_t recipient_count;
    /**
     * How the file key is wrapped for each RSA recipient; AWZ_KEY_TRANSPORT_RSA_PKCS1 when unset.
     * An EC recipient always gets key agreement.
     */
    awz_key_transport key_transport;
    /**
     * Non-zero to leave the XMP metadata unencrypted, so search tools can read it.
     */
    int32_t plain_metadata;
} awz_recipient_encryption_options;

/**
 * How the caller's own signer signs the hashes of a signing batch: with which hash algorithm and,
 * for an RSA key, with which padding. The key type comes from the certificate. Zero leaves a field
 * unset; NULL in place of the struct gives SHA-256, and PKCS #1 v1.5 for an RSA key.
 */
typedef struct awz_external_signer {
    /**
     * The size of this struct: set it to sizeof(awz_external_signer).
     */
    size_t size;
    /**
     * The hash algorithm; AWZ_HASH_SHA256 when unset.
     */
    awz_hash_algorithm hash_algorithm;
    /**
     * Non-zero to sign with RSASSA-PSS (MGF1 with the same hash, a salt as long as the hash) in
     * place of PKCS #1 v1.5; only for an RSA certificate.
     */
    int32_t rsa_pss;
} awz_external_signer;

/**
 * A file held in memory, for awz_template_options.resources: an include, an image or a style sheet
 * that a template names by reference. Zero and NULL leave a field unset.
 */
typedef struct awz_template_resource {
    /**
     * The size of this struct: set it to sizeof(awz_template_resource) in every entry.
     */
    size_t size;
    /**
     * The reference that the template uses, NUL-terminated UTF-8, such as "img/logo.png" or
     * "parts/footer.axt". References match exactly, with case, except that a backslash matches a
     * slash and a leading ./ is ignored. Each reference may appear once.
     */
    const char* reference;
    /**
     * The bytes of the file. The library copies them. NULL only with length 0.
     */
    const uint8_t* data;
    /**
     * The number of bytes of data.
     */
    size_t length;
    /**
     * The media type, NUL-terminated UTF-8, such as "image/png"; NULL to take it from the extension
     * of the reference.
     */
    const char* media_type;
} awz_template_resource;

/**
 * Where a template reads its includes, images and style sheets, and how it translates t:key keys.
 * Zero and NULL keep the default, unless set names the field. The default reads files under the
 * working directory of the process, refuses absolute paths and paths outside that folder, and loads
 * no URLs. Data URIs always work, up to max_data_uri_bytes. Files in resources come first.
 */
typedef struct awz_template_options {
    /**
     * The size of this struct: set it to sizeof(awz_template_options).
     */
    size_t size;
    /**
     * Says which fields are set although they are zero: AWZ_TEMPLATE_SET_* values combined with |.
     */
    uint32_t set;
    /**
     * Non-zero to read no files: only data URIs, and URLs when allow_urls is set. It cannot go with
     * base_path, allow_absolute_paths or allow_outside_base_path.
     */
    int32_t files_off;
    /**
     * The folder that relative paths start from, NUL-terminated UTF-8; NULL for the working
     * directory of the process at the time of the call. A relative base path starts from the
     * working directory.
     */
    const char* base_path;
    /**
     * Non-zero to read absolute paths and file: URIs too.
     */
    int32_t allow_absolute_paths;
    /**
     * Non-zero to read relative paths that lead out of base_path, such as ../shared/logo.png.
     */
    int32_t allow_outside_base_path;
    /**
     * Non-zero to load https:// URLs. Without allowed_base_urls every https:// URL loads.
     */
    int32_t allow_urls;
    /**
     * Non-zero to load http:// URLs too. It needs allow_urls.
     */
    int32_t allow_http;
    /**
     * The URLs that references must start with, one per line, NUL-terminated UTF-8, such as
     * "https://cdn.example.com/assets/"; NULL or empty for any URL. It needs allow_urls.
     */
    const char* allowed_base_urls;
    /**
     * The largest decoded data URI in bytes; zero for the default of 16 MiB, unless set holds
     * AWZ_TEMPLATE_SET_MAX_DATA_URI_BYTES. It can only lower the limit: templates accept no data
     * URI over 16 MiB, so a larger value acts as 16 MiB.
     */
    size_t max_data_uri_bytes;
    /**
     * Files held in memory: an array of resource_count entries, NULL for none. A template looks a
     * reference up here before it reads a file, also with files_off. The library copies the files.
     */
    const awz_template_resource* resources;
    /**
     * The number of entries in resources, at most 4096.
     */
    size_t resource_count;
    /**
     * The translations of the t:key keys as a JSON object, NUL-terminated UTF-8; NULL for none.
     * Each culture, such as "de" or "de-AT", holds an object of namespaces, and each namespace
     * holds the content of a locales file: {"de":{"time":{"invoice":{"total":"Summe"}}}} translates
     * time:invoice.total. A culture falls back to its parents (de-AT, then de) before the element
     * text is used.
     */
    const char* translations;
} awz_template_options;

/**
 * Signs an XML document, such as a UBL, Facturae or FatturaPA invoice, with an XAdES signature.
 *
 * As XadesSigner.SignAsync with a CertificateSigner in .NET. The levels are those of
 * awz_pades_level: AWZ_PADES_BASELINE_B to AWZ_PADES_BASELINE_LTA give XAdES B-B to B-LTA. With an
 * RSA key and a fixed signing_time, the same calls give the same bytes. To check the result, call
 * awz_xml_signatures.
 *
 * @param xml The document's bytes. The library copies them, so the caller may free them as soon as
 *    the call returns.
 * @param length The number of bytes.
 * @param options The key, as for awz_document_sign: pkcs12, pkcs12_path, or certificate with
 *    private_key, and chain, password, signing_time, level and timestamp_url. The fields of a PDF
 *    signature (field, reason, location, contact_info, signer_name, page, the rectangle,
 *    appearance_text and certification) must stay unset. The library reads the key during the call
 *    only.
 * @param ades The profile, the claimed role and the signature identifier; NULL for a generic
 *    enveloped signature.
 * @param out_xml Receives the signed document. Free it with awz_free.
 * @param out_length Receives the number of bytes.
 * @return AWZ_OK; AWZ_ERROR_LICENSE when the licence does not enable e-invoicing, or the level is
 *    B-LT or B-LTA and it does not enable signature workflows; AWZ_ERROR_INVALID_ARGUMENT when
 *    options is NULL, no key or two keys are given, a field is out of range, a PDF field is set, or
 *    a level above AWZ_PADES_BASELINE_B has no timestamp_url; AWZ_ERROR_DATA when the key cannot be
 *    read, or the document is not well-formed XML or holds a DTD; AWZ_ERROR_IO when pkcs12_path
 *    cannot be read; AWZ_ERROR_SIGNATURE when the document does not fit the profile (AWZ_XADES_UBL
 *    on a document that is not UBL), it uses the signature identifier already, or a service fails.
 */
AWZ_API awz_status AWZ_CALL awz_xml_sign(const uint8_t* xml, size_t length, const awz_signature_options* options, const awz_ades_options* ades, uint8_t** out_xml, size_t* out_length);

/**
 * Signs content, such as a FatturaPA invoice, with a CAdES signature: the .p7m file, or a detached
 * .p7s file.
 *
 * As CadesSigner.SignAsync with a CertificateSigner in .NET. With an RSA key and a fixed
 * signing_time, the same calls give the same bytes. To check the result, call awz_p7m_signatures.
 *
 * @param content The content's bytes. The library copies them, so the caller may free them as soon
 *    as the call returns.
 * @param length The number of bytes.
 * @param options The key, as for awz_xml_sign. The level is AWZ_PADES_BASELINE_B or
 *    AWZ_PADES_BASELINE_T.
 * @param ades detached for a .p7s file; NULL for a .p7m file. profile, claimed_role and
 *    signature_id must stay unset.
 * @param out_p7m Receives the DER of the CMS ContentInfo. Free it with awz_free.
 * @param out_length Receives the number of bytes.
 * @return AWZ_OK; AWZ_ERROR_LICENSE when the licence does not enable e-invoicing;
 *    AWZ_ERROR_INVALID_ARGUMENT as for awz_xml_sign, and when the level is above
 *    AWZ_PADES_BASELINE_T; AWZ_ERROR_DATA when the key cannot be read; AWZ_ERROR_IO when
 *    pkcs12_path cannot be read; AWZ_ERROR_SIGNATURE when the time-stamping service fails.
 */
AWZ_API awz_status AWZ_CALL awz_p7m_sign(const uint8_t* content, size_t length, const awz_signature_options* options, const awz_ades_options* ades, uint8_t** out_p7m, size_t* out_length);

/**
 * Starts an XAdES or CAdES signature with your own signer, such as an HSM or a remote signing
 * service.
 *
 * As XadesSigner.SignAsync or CadesSigner.SignAsync with your own ISigner in .NET. The steps: read
 * the hash with awz_ades_signing_hash, sign it with your signer, give the value to
 * awz_ades_signing_finish, which returns the signed file, and free the signing. A signer of your
 * own is a signature workflow: it needs a licence that enables it.
 *
 * @param format AWZ_ADES_XADES for an XML signature as awz_xml_sign makes it, AWZ_ADES_CADES for a
 *    CMS signature as awz_p7m_sign makes it.
 * @param data The document or the content. The library copies it, so the caller may free it as soon
 *    as the call returns.
 * @param length The number of bytes.
 * @param options As for awz_xml_sign or awz_p7m_sign, but with the signer's certificate
 *    (certificate, PEM or DER) and its chain, and no key: leave pkcs12, pkcs12_path, private_key
 *    and password unset.
 * @param ades As for awz_xml_sign or awz_p7m_sign; may be NULL.
 * @param signer The hash algorithm and the RSA padding of your signer; NULL gives SHA-256, and PKCS
 *    #1 v1.5 for an RSA key.
 * @param out_signing Receives the signing. Free it with awz_ades_signing_free.
 * @return AWZ_OK; AWZ_ERROR_LICENSE when the licence does not enable e-invoicing and signature
 *    workflows, before your signer receives a hash; the other statuses as for awz_xml_sign or
 *    awz_p7m_sign, and AWZ_ERROR_INVALID_ARGUMENT when a key is given or no certificate.
 */
AWZ_API awz_status AWZ_CALL awz_ades_signing_new(awz_ades_format format, const uint8_t* data, size_t length, const awz_signature_options* options, const awz_ades_options* ades, const awz_external_signer* signer, awz_ades_signing** out_signing);

/**
 * Returns the hash your signer signs.
 *
 * Sign the hash as it is, without hashing it again: PKCS #1 v1.5 or RSASSA-PSS for an RSA key, as
 * awz_external_signer says, or ECDSA with a DER-encoded Ecdsa-Sig-Value for an EC key.
 *
 * @param signing The signing, before awz_ades_signing_finish.
 * @param out_hash Receives the hash, made with the hash algorithm of the signing: of the canonical
 *    SignedInfo for XAdES, of the DER-encoded signed attributes for CAdES. Free it with awz_free.
 * @param out_length Receives the number of bytes: 32 for SHA-256, 48 for SHA-384, 64 for SHA-512.
 * @return AWZ_OK; AWZ_ERROR_INVALID_ARGUMENT when the signing is finished;
 *    AWZ_ERROR_INVALID_HANDLE.
 */
AWZ_API awz_status AWZ_CALL awz_ades_signing_hash(awz_ades_signing* signing, uint8_t** out_hash, size_t* out_length);

/**
 * Writes the value of your signer into the signature and returns the signed file.
 *
 * From B-T on, the signature gets its time-stamp here, and from B-LT on its validation data. The
 * call runs once; free the signing after it.
 *
 * @param signing The signing.
 * @param value The signature value of the hash. The library copies it during the call.
 * @param length The number of bytes.
 * @param out_data Receives the signed XML document, or the DER of the CMS ContentInfo. Free it with
 *    awz_free.
 * @param out_length Receives the number of bytes.
 * @return AWZ_OK; AWZ_ERROR_INVALID_ARGUMENT when value is NULL or empty, or the signing is
 *    finished already; AWZ_ERROR_SIGNATURE when the time-stamping service or a revocation service
 *    fails; AWZ_ERROR_INVALID_HANDLE.
 */
AWZ_API awz_status AWZ_CALL awz_ades_signing_finish(awz_ades_signing* signing, const uint8_t* value, size_t length, uint8_t** out_data, size_t* out_length);

/**
 * Frees a signing, also one that did not finish.
 *
 * Freeing a handle twice, or a handle of another kind, is reported through awz_last_error_message
 * and otherwise ignored. A valid or NULL handle leaves the last error as it is.
 *
 * @param signing The signing, or NULL (then nothing happens).
 */
AWZ_API void AWZ_CALL awz_ades_signing_free(awz_ades_signing* signing);

/**
 * Checks every XML signature of a document and returns the report as JSON.
 *
 * As XadesValidator.Validate in .NET. integrity, trust and revocation take the values of
 * awz_document_signatures; level is B-B, B-T, B-LT, B-LTA or null. valid is true when the signature
 * holds: valid integrity, the whole document covered, time-stamps that are not invalid, a chain
 * that is not untrusted, a certificate that is not revoked and no policy problem. A document
 * without signatures gives all_valid false and an empty list. Checking is free and needs no
 * licence.
 *
 * @param xml The document's bytes, such as a signed invoice or a trusted list.
 * @param length The number of bytes.
 * @param options The roots, trust anchors and trusted lists to trust and the time to check at; NULL
 *    checks the chains against the system's roots, now. detached_content must stay unset.
 * @param out_json Receives a JSON object, NUL-terminated UTF-8:
 *    {"all_valid":true,"signatures":[...],"diagnostics":[...],"content":null}. Each signature has
 *    format (xades or cades), id, signer_name, certificate_subject, certificate_sha256,
 *    signing_time and timestamp_time (in UTC, such as 2026-11-03T09:00:00Z), integrity, problems,
 *    covers_whole_document, timestamp_valid, archive_timestamp_valid, trust, trust_problems,
 *    revocation, level, policy_identifier, policy_known, policy_problems, claimed_roles,
 *    weak_algorithms, qualified_certificate, qualifications (jurisdiction, qualified and anchor for
 *    each trust anchor the chain ends at) and valid. Free it with awz_free.
 * @param out_length Receives the length in bytes, without the NUL; may be NULL.
 * @return AWZ_OK, also when a signature fails; AWZ_ERROR_DATA when the document is not well-formed
 *    XML or holds a DTD, a certificate cannot be read, or a trusted list cannot be read or its
 *    signature does not hold; AWZ_ERROR_INVALID_ARGUMENT when a field is out of range.
 */
AWZ_API awz_status AWZ_CALL awz_xml_signatures(const uint8_t* xml, size_t length, const awz_ades_verify_options* options, char** out_json, size_t* out_length);

/**
 * Checks a CAdES signature, such as a signed FatturaPA .p7m file, and returns the report as JSON.
 *
 * As CadesValidator.Validate in .NET. Checking is free and needs no licence.
 *
 * @param p7m The .p7m or .p7s file: DER, BER or base64 of either.
 * @param length The number of bytes.
 * @param options As for awz_xml_signatures; for a detached .p7s file, the content in
 *    detached_content.
 * @param out_json Receives the report as for awz_xml_signatures, with content: the signed content
 *    of a .p7m file in base64, such as the invoice XML; null for a detached .p7s file. Free it with
 *    awz_free.
 * @param out_length Receives the length in bytes, without the NUL; may be NULL.
 * @return AWZ_OK, also when the signature fails; AWZ_ERROR_DATA and AWZ_ERROR_INVALID_ARGUMENT as
 *    for awz_xml_signatures.
 */
AWZ_API awz_status AWZ_CALL awz_p7m_signatures(const uint8_t* p7m, size_t length, const awz_ades_verify_options* options, char** out_json, size_t* out_length);

/**
 * Runs a coarse operation of the bridge that the browser package uses: JSON and a PDF file in,
 * bytes and text out, with the error codes of the browser package.
 *
 * The same code runs in the browser package, so the call gives the same bytes and the same error
 * codes there. It is the browser contract: a template with einvoice="…" is refused with
 * "license-required", and there are no JavaScript elements, filters or resolvers. For e-invoices
 * and for templates that read files, use awz_template_parse_with_options and awz_template_render.
 * The call always uses the managed text shaper, as the browser package does: the shaper that
 * awz_text_shaper_set chooses does not apply here.
 *
 * @param operation The operation, UTF-8: "render", "check", "page-count", "extract-text",
 *    "extract-pages", "fields", "fill", "edit", "merge", "split" or "inspect". The page "The coarse
 *    operations" (hosting/bridge) of the documentation describes each one.
 * @param request_json The request as a JSON object, UTF-8, such as {"template":"…","data":{…}} for
 *    "render"; NULL for none.
 * @param pdf The PDF file of the operations on a file. The library reads it during the call. NULL
 *    with pdf_length 0 for "render" and "check". For "merge", the first file; the request names the
 *    others.
 * @param pdf_length The number of bytes.
 * @param out_data Receives the bytes the operation gives, such as the PDF file of "render", "fill",
 *    "edit" and "merge"; NULL for an operation that gives none. Free them with awz_free.
 * @param out_data_length Receives the number of bytes.
 * @param out_text Receives the text the operation gives, NUL-terminated UTF-8: JSON for every
 *    operation but "extract-text", which gives plain text; NULL for "render". Free it with
 *    awz_free.
 * @param out_text_length Receives the length of the text in bytes, without the NUL; may be NULL.
 * @param out_error On a failure, receives the error as JSON:
 *    {"code":"…","message":"…","diagnostics":[…]}, with the code of the browser package, such as
 *    "template" or "invalid-pdf". NULL on success. Free it with awz_free. May be NULL.
 * @return AWZ_OK; AWZ_ERROR_INVALID_ARGUMENT for an unknown operation, a request that is not a JSON
 *    object or a missing field; AWZ_ERROR_TEMPLATE when the template has errors or its content does
 *    not fit; AWZ_ERROR_PDF when the bytes are not a PDF file the library can read;
 *    AWZ_ERROR_LICENSE for a locked feature; AWZ_ERROR_ENCRYPTION when an encrypted file needs a
 *    password or the password is wrong; AWZ_ERROR_UNSUPPORTED for a feature this call does not
 *    have; AWZ_ERROR_INTERNAL for an unexpected error.
 */
AWZ_API awz_status AWZ_CALL awz_bridge_call(const char* operation, const char* request_json, const uint8_t* pdf, size_t pdf_length, uint8_t** out_data, size_t* out_data_length, char** out_text, size_t* out_text_length, char** out_error);

/**
 * Reads an invoice XML and writes it again with a profile and a syntax, for example a CII invoice
 * as XRechnung in UBL.
 *
 * As EInvoiceXml.Read, then EInvoiceXml.Write with validation, in .NET. Use it to write an
 * XRechnung in CII or UBL or a Peppol BIS Billing 3 invoice in UBL to send on its own, to change
 * the profile, or to check an invoice before it is sent. Peppol is UBL only: with
 * AWZ_EINVOICE_PEPPOL, pass AWZ_EINVOICE_SYNTAX_UBL; the result is the bytes of Peppol.Write.
 * ebInterface is written as version 6.1 for the EN 16931 profile only: with
 * AWZ_EINVOICE_SYNTAX_EBINTERFACE, pass AWZ_EINVOICE_EN16931, or AWZ_EINVOICE_AUTO for a CII or UBL
 * file that names EN 16931 (an ebInterface file names no profile); the result is the bytes of
 * EbInterface.Write. awz_document_create_einvoice always embeds CII, so to embed an XRechnung, pass
 * the XML with AWZ_EINVOICE_XRECHNUNG there instead.
 *
 * @param xml The invoice XML, in CII, UBL or ebInterface 4.3 to 6.1. The library reads it during
 *    the call. NULL with length 0 is empty XML.
 * @param length The number of bytes.
 * @param profile The profile to write; AWZ_EINVOICE_AUTO for the profile the XML names.
 * @param syntax The syntax to write: AWZ_EINVOICE_SYNTAX_CII, AWZ_EINVOICE_SYNTAX_UBL or
 *    AWZ_EINVOICE_SYNTAX_EBINTERFACE.
 * @param out_xml Receives the new XML, UTF-8. Free it with awz_free.
 * @param out_length Receives the number of bytes.
 * @return AWZ_OK; AWZ_ERROR_DATA when the XML is not an invoice the library can read;
 *    AWZ_ERROR_CONFORMANCE when the invoice breaks a rule of the profile, with the rules in the
 *    message; AWZ_ERROR_INVALID_ARGUMENT when the profile or syntax is unknown, or the XML names no
 *    profile and profile is AWZ_EINVOICE_AUTO, or the profile is AWZ_EINVOICE_PEPPOL (or the XML
 *    names Peppol) and the syntax is not AWZ_EINVOICE_SYNTAX_UBL, or the syntax is
 *    AWZ_EINVOICE_SYNTAX_EBINTERFACE and the profile is not EN 16931.
 */
AWZ_API awz_status AWZ_CALL awz_einvoice_convert_xml(const uint8_t* xml, size_t length, awz_einvoice_profile profile, awz_einvoice_syntax syntax, uint8_t** out_xml, size_t* out_length);

/**
 * Reads an invoice XML and writes it again in a profile named by its registry identifier, such as
 * "ro-cius" or "xrechnung".
 *
 * As EInvoiceXml.Read, then EInvoiceXml.Write with an EInvoiceProfileDefinition, in .NET. It
 * addresses a profile by its identifier in the profile registry, so a new CIUS needs no new value
 * of awz_einvoice_profile: it is a new entry in the registry. For a profile without its own
 * specification identifier (BT-24), such as the shipped ones, the result is the same as
 * awz_einvoice_convert_xml with the matching awz_einvoice_profile value.
 *
 * @param xml The invoice XML, in CII, UBL or ebInterface 4.3 to 6.1. The library reads it during
 *    the call. NULL with length 0 is empty XML.
 * @param length The number of bytes.
 * @param profile The identifier of the profile to write, UTF-8, such as "en16931", "xrechnung",
 *    "peppol" or "ro-cius" (awz_einvoice_profiles lists them); NULL or "" for the profile the XML
 *    names.
 * @param profiles_json Further profiles as JSON in the format of awz_einvoice_profiles, UTF-8; they
 *    add to or replace the shipped ones for this call. NULL for the shipped profiles only.
 * @param syntax The syntax to write: AWZ_EINVOICE_SYNTAX_CII, AWZ_EINVOICE_SYNTAX_UBL or
 *    AWZ_EINVOICE_SYNTAX_EBINTERFACE. The profile must be defined for it.
 * @param out_xml Receives the new XML, UTF-8. Free it with awz_free.
 * @param out_length Receives the number of bytes.
 * @return AWZ_OK; AWZ_ERROR_DATA when the XML is not an invoice the library can read;
 *    AWZ_ERROR_CONFORMANCE when the invoice breaks a rule of the profile, with the rules in the
 *    message; AWZ_ERROR_INVALID_ARGUMENT when the profile is unknown, profiles_json is not valid,
 *    the syntax is unknown or the profile is not defined for it, or the XML names no profile and
 *    profile is NULL or "".
 */
AWZ_API awz_status AWZ_CALL awz_einvoice_convert_xml_profile(const uint8_t* xml, size_t length, const char* profile, const char* profiles_json, awz_einvoice_syntax syntax, uint8_t** out_xml, size_t* out_length);

/**
 * Lists the e-invoice profiles the library ships, as JSON: the profile registry, one entry per
 * profile with its identifier, base, specification identifier (BT-24), syntaxes, PDF form, schema
 * sets, rule packs, code-list overlays and key dates.
 *
 * As EInvoiceProfileRegistry.Default.ToJson in .NET. The format is described on the e-invoicing
 * documentation page "Profile registry".
 *
 * @param out_json Receives the JSON, UTF-8, in the format profiles_json of
 *    awz_einvoice_convert_xml_profile reads. Free it with awz_free.
 * @param out_length Receives the number of bytes, without a terminating NUL.
 * @return AWZ_OK; AWZ_ERROR_INVALID_ARGUMENT when out_json is NULL.
 */
AWZ_API awz_status AWZ_CALL awz_einvoice_profiles(char** out_json, size_t* out_length);

/**
 * Reads an invoice XML into the EN 16931 JSON form, and checks it.
 *
 * As EInvoiceXml.Read, then InvoiceJson.Write and EInvoiceXmlDocument.Validate, in .NET. invoice is
 * the JSON form that InvoiceJson.Read and the template engine read, so an ERP can map it without a
 * CII or UBL parser. edition is 2017 or 2026, the edition of EN 16931-1 the invoice follows.
 * profile is the awz_einvoice_profile name of the base profile (such as "xrechnung"), profile_id
 * the identifier in the profile registry (such as "ro-cius"); both are null when the file names no
 * profile the library knows. warnings lists what the reader could not map onto the model.
 * rule_packs names the rule packs the check used, such as "cen-1.3.16".
 *
 * @param xml The invoice XML, in CII, UBL or ebInterface 4.3 to 6.1. The library reads it during
 *    the call. NULL with length 0 is empty XML.
 * @param length The number of bytes.
 * @param profiles_json Further profiles as JSON in the format of awz_einvoice_profiles, UTF-8; they
 *    add to or replace the shipped ones for this call. NULL for the shipped profiles only.
 * @param out_json Receives the result as JSON, UTF-8: syntax, standard, profile, profile_id,
 *    guideline_id, edition, warnings, valid, violations, rule_packs and invoice, the invoice in the
 *    EN 16931 JSON form. Free it with awz_free.
 * @param out_length Receives the number of bytes, without the NUL; may be NULL.
 * @return AWZ_OK, also when the invoice breaks rules (valid is then false); AWZ_ERROR_DATA when the
 *    XML is not an invoice the library can read; AWZ_ERROR_INVALID_ARGUMENT when out_json is NULL
 *    or profiles_json is not valid.
 */
AWZ_API awz_status AWZ_CALL awz_einvoice_read_xml(const uint8_t* xml, size_t length, const char* profiles_json, char** out_json, size_t* out_length);

/**
 * Checks an invoice XML against the schema of its syntax and the rules of its profile, and returns
 * the report.
 *
 * As EInvoiceXml.Read, then EInvoiceXmlDocument.Validate, in .NET. It checks the profile the file
 * names (EN 16931 when the profile is unknown) and reports the schema violations first. Use it to
 * check an incoming invoice before it is booked; awz_einvoice_read_xml returns the same report
 * together with the data.
 *
 * @param xml The invoice XML, in CII, UBL or ebInterface 4.3 to 6.1. The library reads it during
 *    the call. NULL with length 0 is empty XML.
 * @param length The number of bytes.
 * @param profiles_json Further profiles as JSON in the format of awz_einvoice_profiles, UTF-8; they
 *    add to or replace the shipped ones for this call. NULL for the shipped profiles only.
 * @param out_json Receives the report as JSON, UTF-8: the members of awz_einvoice_read_xml without
 *    invoice. Free it with awz_free.
 * @param out_length Receives the number of bytes, without the NUL; may be NULL.
 * @return AWZ_OK, also when the invoice breaks rules (valid is then false); AWZ_ERROR_DATA when the
 *    XML is not an invoice the library can read; AWZ_ERROR_INVALID_ARGUMENT when out_json is NULL
 *    or profiles_json is not valid.
 */
AWZ_API awz_status AWZ_CALL awz_einvoice_validate_xml(const uint8_t* xml, size_t length, const char* profiles_json, char** out_json, size_t* out_length);

/**
 * Writes the XML of an e-invoice from the invoice data in the EN 16931 JSON form, with a profile
 * and a syntax.
 *
 * As InvoiceJson.Read, then EInvoiceXml.Write with validation, in .NET. Totals and the VAT
 * breakdown are calculated from the lines. Use awz_document_create_einvoice to embed the result in
 * a PDF as ZUGFeRD or Factur-X, and awz_einvoice_validate_json to see every broken rule without
 * writing. The JSON form is a stable contract: the member names of InvoiceJson, with the optional
 * edition member (2017 when left out) for the edition of EN 16931-1.
 *
 * @param json The invoice in the EN 16931 JSON form, UTF-8, as InvoiceJson.Read reads it in .NET:
 *    number, issueDate, seller, buyer, lines, payment and so on. The result of
 *    awz_einvoice_read_xml works too: its invoice member is read.
 * @param profile The profile to write: AWZ_EINVOICE_MINIMUM to AWZ_EINVOICE_PEPPOL.
 *    AWZ_EINVOICE_AUTO is refused, because the JSON names no profile.
 * @param syntax The syntax to write: AWZ_EINVOICE_SYNTAX_CII, AWZ_EINVOICE_SYNTAX_UBL or
 *    AWZ_EINVOICE_SYNTAX_EBINTERFACE.
 * @param out_xml Receives the XML, UTF-8. Free it with awz_free.
 * @param out_length Receives the number of bytes.
 * @return AWZ_OK; AWZ_ERROR_DATA when the JSON is not valid, or a required business term is missing
 *    or a value has the wrong form, with the JSON path and the business term (BT-n) of each in the
 *    message; AWZ_ERROR_CONFORMANCE when the invoice breaks a rule of the profile, with the rules
 *    in the message; AWZ_ERROR_INVALID_ARGUMENT when json or out_xml is NULL, the profile is
 *    AWZ_EINVOICE_AUTO or unknown, the syntax is unknown, or the profile is not defined for the
 *    syntax (Peppol is UBL only, ebInterface is EN 16931 only); AWZ_ERROR_LICENSE without an
 *    e-invoicing licence.
 */
AWZ_API awz_status AWZ_CALL awz_einvoice_write_json(const char* json, awz_einvoice_profile profile, awz_einvoice_syntax syntax, uint8_t** out_xml, size_t* out_length);

/**
 * Checks invoice data in the EN 16931 JSON form against the rules of a profile, without writing
 * XML, and returns the report.
 *
 * As InvoiceJson.Read, then EInvoiceValidator.Validate, in .NET. It runs the rules that
 * awz_einvoice_write_json runs before it writes, so an invoice that is valid here is written there.
 * The schema of the XML is checked only when the XML is written.
 *
 * @param json The invoice in the EN 16931 JSON form, UTF-8, as for awz_einvoice_write_json.
 * @param profile The profile to check: AWZ_EINVOICE_MINIMUM to AWZ_EINVOICE_PEPPOL.
 *    AWZ_EINVOICE_AUTO is refused.
 * @param out_json Receives the report as JSON, UTF-8: profile, edition, valid, violations,
 *    rule_packs, uncovered_rule_packs and rule_pack_notice, as in the report of
 *    awz_einvoice_validate_xml. Free it with awz_free.
 * @param out_length Receives the number of bytes, without the NUL; may be NULL.
 * @return AWZ_OK, also when the invoice breaks rules (valid is then false); AWZ_ERROR_DATA when the
 *    JSON is not valid, or a required business term is missing or a value has the wrong form, with
 *    the JSON path and the business term (BT-n) of each in the message; AWZ_ERROR_INVALID_ARGUMENT
 *    when json or out_json is NULL, or the profile is AWZ_EINVOICE_AUTO or unknown;
 *    AWZ_ERROR_LICENSE without an e-invoicing licence.
 */
AWZ_API awz_status AWZ_CALL awz_einvoice_validate_json(const char* json, awz_einvoice_profile profile, char** out_json, size_t* out_length);

/**
 * Writes the XML of an e-invoice from the invoice data in the EN 16931 JSON form, with a profile of
 * the profile registry and a syntax.
 *
 * As InvoiceJson.Read, then EInvoiceXml.Write with an EInvoiceProfileDefinition, in .NET. It
 * addresses a profile as awz_einvoice_convert_xml_profile does, so a CIUS such as RO_CIUS is
 * written from invoice data without a value of awz_einvoice_profile. For a shipped profile without
 * its own specification identifier (BT-24), the XML is the one of awz_einvoice_write_json with the
 * matching awz_einvoice_profile value.
 *
 * @param json The invoice in the EN 16931 JSON form, UTF-8, as for awz_einvoice_write_json.
 * @param profile_id The identifier of the profile to write, UTF-8, such as "ro-cius" or "cius-fr"
 *    (awz_einvoice_profiles lists them). NULL or "" is refused, because the JSON names no profile.
 * @param profiles_json Further profiles as JSON in the format of awz_einvoice_profiles, UTF-8; they
 *    add to or replace the shipped ones for this call. NULL for the shipped profiles only.
 * @param syntax The syntax to write: AWZ_EINVOICE_SYNTAX_CII, AWZ_EINVOICE_SYNTAX_UBL or
 *    AWZ_EINVOICE_SYNTAX_EBINTERFACE. The profile must be defined for it.
 * @param out_xml Receives the XML, UTF-8. Free it with awz_free.
 * @param out_length Receives the number of bytes.
 * @return AWZ_OK; AWZ_ERROR_DATA when the JSON is not valid, or a required business term is missing
 *    or a value has the wrong form; AWZ_ERROR_CONFORMANCE when the invoice breaks a rule of the
 *    profile, with the rules in the message; AWZ_ERROR_INVALID_ARGUMENT when json or out_xml is
 *    NULL, profile_id is NULL, "" or unknown, profiles_json is not valid, the syntax is unknown or
 *    the profile is not defined for it; AWZ_ERROR_LICENSE without an e-invoicing licence.
 */
AWZ_API awz_status AWZ_CALL awz_einvoice_write_json_profile(const char* json, const char* profile_id, const char* profiles_json, awz_einvoice_syntax syntax, uint8_t** out_xml, size_t* out_length);

/**
 * Checks invoice data in the EN 16931 JSON form against the rules of a profile of the profile
 * registry, with the rule packs you choose, without writing XML, and returns the report.
 *
 * As InvoiceJson.Read, then EInvoiceValidator.Validate with an EInvoiceProfileDefinition,
 * EInvoiceValidationMode.Writing and EInvoiceValidationOptions, in .NET. It runs the rules that
 * awz_einvoice_write_json_profile runs before it writes.
 *
 * @param json The invoice in the EN 16931 JSON form, UTF-8, as for awz_einvoice_write_json.
 * @param profile_id The identifier of the profile to check, UTF-8, such as "ro-cius"
 *    (awz_einvoice_profiles lists them). NULL or "" is refused.
 * @param profiles_json Further profiles as JSON in the format of awz_einvoice_profiles, UTF-8; NULL
 *    for the shipped profiles only.
 * @param rule_packs_json Further rule packs as JSON in the format of awz_einvoice_rule_packs,
 *    UTF-8; NULL for the shipped packs only.
 * @param pins Pinned packs, UTF-8: family=pack items, comma-separated, such as "peppol=3.0.21";
 *    NULL or "" for none.
 * @param date The date the packs are selected for, UTF-8, in the form yyyy-MM-dd; NULL or "" for
 *    the issue date (BT-2) of the invoice.
 * @param out_json Receives the report as JSON, UTF-8: profile (the awz_einvoice_profile name of the
 *    base profile), profile_id, edition, valid, violations, rule_packs, uncovered_rule_packs and
 *    rule_pack_notice. Free it with awz_free.
 * @param out_length Receives the number of bytes, without the NUL; may be NULL.
 * @return AWZ_OK, also when the invoice breaks rules (valid is then false); AWZ_ERROR_DATA when the
 *    JSON is not valid, or a required business term is missing or a value has the wrong form;
 *    AWZ_ERROR_INVALID_ARGUMENT when json or out_json is NULL, profile_id is NULL, "" or unknown,
 *    profiles_json or rule_packs_json is not valid, a pin names no pack of its family, or the date
 *    is not valid; AWZ_ERROR_LICENSE without an e-invoicing licence.
 */
AWZ_API awz_status AWZ_CALL awz_einvoice_validate_json_profile(const char* json, const char* profile_id, const char* profiles_json, const char* rule_packs_json, const char* pins, const char* date, char** out_json, size_t* out_length);

/**
 * Checks an invoice XML and returns the report in English, German or French: the rule texts and the
 * messages in the language.
 *
 * As EInvoiceXml.Read, EInvoiceXmlDocument.Validate and EInvoiceReport.Create, then
 * EInvoiceReport.ToJson, in .NET. It checks what awz_einvoice_validate_xml checks; each violation
 * adds text, what the rule requires in the language of the report, to the rule and the English
 * message, and message_localized, the message in the language of the report. Every binding and the
 * command line return the same JSON.
 *
 * @param xml The invoice XML, in CII, UBL or ebInterface 4.3 to 6.1. The library reads it during
 *    the call. NULL with length 0 is empty XML.
 * @param length The number of bytes.
 * @param profiles_json Further profiles as JSON in the format of awz_einvoice_profiles, UTF-8; they
 *    add to or replace the shipped ones for this call. NULL for the shipped profiles only.
 * @param language The language of the report, UTF-8: "en", "de" or "fr", also with a region such as
 *    "de-AT"; NULL or "" for English.
 * @param out_json Receives the report as JSON, UTF-8, in the format of the schema
 *    einvoice-report-1.schema.json: report, version, language, title, valid, lossless, syntax,
 *    profile, errors, warnings, violations, lost_terms and rule_packs. Free it with awz_free.
 * @param out_length Receives the number of bytes, without the NUL; may be NULL.
 * @return AWZ_OK, also when the invoice breaks rules (valid is then false); AWZ_ERROR_DATA when the
 *    XML is not an invoice the library can read; AWZ_ERROR_INVALID_ARGUMENT when out_json is NULL,
 *    profiles_json is not valid or the language is not en, de or fr.
 */
AWZ_API awz_status AWZ_CALL awz_einvoice_report_xml(const uint8_t* xml, size_t length, const char* profiles_json, const char* language, char** out_json, size_t* out_length);

/**
 * Checks an invoice XML and returns the report in English, German or French as a PDF/A file that is
 * also PDF/UA-1.
 *
 * As EInvoiceXml.Read, EInvoiceXmlDocument.Validate and EInvoiceReport.Create, then
 * EInvoiceReport.ToPdf, in .NET. The PDF shows what awz_einvoice_report_xml returns as JSON: the
 * profile, the result, the errors and the warnings with the rule texts in the language and the
 * English details.
 *
 * @param xml The invoice XML, in CII, UBL or ebInterface 4.3 to 6.1. The library reads it during
 *    the call. NULL with length 0 is empty XML.
 * @param length The number of bytes.
 * @param profiles_json Further profiles as JSON in the format of awz_einvoice_profiles, UTF-8; NULL
 *    for the shipped profiles only.
 * @param language The language of the report, UTF-8: "en", "de" or "fr", also with a region such as
 *    "de-AT"; NULL or "" for English.
 * @param font A TrueType or OpenType font to set the report in and embed, since PDF/A embeds every
 *    font. The library reads it during the call.
 * @param font_length The number of bytes of the font.
 * @param pdfa The PDF/A level, UTF-8: "pdfa-2a", "pdfa-2b", "pdfa-2u", "pdfa-3a", "pdfa-3b" or
 *    "pdfa-3u"; NULL or "" for pdfa-2a.
 * @param out_pdf Receives the PDF. Free it with awz_free.
 * @param out_length Receives the number of bytes of the PDF.
 * @return AWZ_OK, also when the invoice breaks rules; AWZ_ERROR_DATA when the XML is not an invoice
 *    the library can read; AWZ_ERROR_INVALID_ARGUMENT when out_pdf or out_length is NULL, the font
 *    is missing or not a font, profiles_json is not valid, the language is not en, de or fr, or
 *    pdfa is not a PDF/A-2 or PDF/A-3 level.
 */
AWZ_API awz_status AWZ_CALL awz_einvoice_report_pdf(const uint8_t* xml, size_t length, const char* profiles_json, const char* language, const uint8_t* font, size_t font_length, const char* pdfa, uint8_t** out_pdf, size_t* out_length);

/**
 * Reads an invoice XML, writes it again in a profile and syntax, and returns the conversion report:
 * the check against the target profile and the terms the target could not carry.
 *
 * As EInvoiceXml.Read, then EInvoiceConversion.Write and EInvoiceReport.ForConversion, in .NET. An
 * FA(3) or FatturaPA file is read with KsefInvoice.Read or FatturaPAInvoice.Read, and the report is
 * that of EInvoiceReport.ForConversion with its unread elements as the read losses. With
 * fail_on_loss set, a read that left elements out also fails with AWZ_ERROR_CONFORMANCE. The XML is
 * the same as the one awz_einvoice_convert_xml_profile writes. A term is lost when the XML, read
 * back, does not give its value again: MINIMUM leaves out the lines, ebInterface has no payee, and
 * so on.
 *
 * @param xml The invoice XML, in CII, UBL or ebInterface 4.3 to 6.1, or a Polish FA(3) or Italian
 *    FatturaPA file (also signed as .xml.p7m). The library reads it during the call. NULL with
 *    length 0 is empty XML.
 * @param length The number of bytes.
 * @param profile The identifier of the profile to write, UTF-8, such as "en16931", "basic-wl" or
 *    "xrechnung" (awz_einvoice_profiles lists them); NULL or "" for the profile the XML names, or
 *    "en16931" for an FA(3) or FatturaPA file.
 * @param profiles_json Further profiles as JSON in the format of awz_einvoice_profiles, UTF-8; NULL
 *    for the shipped profiles only.
 * @param syntax The syntax to write: AWZ_EINVOICE_SYNTAX_CII, AWZ_EINVOICE_SYNTAX_UBL or
 *    AWZ_EINVOICE_SYNTAX_EBINTERFACE. The profile must be defined for it.
 * @param language The language of the report, UTF-8: "en", "de" or "fr"; NULL or "" for English.
 * @param fail_on_loss Non-zero to fail with AWZ_ERROR_CONFORMANCE when the target cannot carry
 *    every term of the invoice; 0 to write the XML without them and list them in lost_terms.
 * @param out_xml Receives the new XML, UTF-8. Free it with awz_free.
 * @param out_xml_length Receives the number of bytes of the XML.
 * @param out_json Receives the report as JSON, UTF-8, in the format of awz_einvoice_report_xml,
 *    with report "conversion", lossless and lost_terms. For an FA(3) or FatturaPA file each lost
 *    term also has a step: "read" for an element the read left out (its path then starts with
 *    "read:"), "write" for a term the target cannot carry. Free it with awz_free.
 * @param out_json_length Receives the number of bytes of the report, without the NUL; may be NULL.
 * @return AWZ_OK; AWZ_ERROR_DATA when the XML is not an invoice the library can read;
 *    AWZ_ERROR_CONFORMANCE when the invoice breaks a rule of the target profile, or when
 *    fail_on_loss is set and terms would be lost, with the rules or the terms in the message;
 *    AWZ_ERROR_INVALID_ARGUMENT as for awz_einvoice_convert_xml_profile, or when out_xml or
 *    out_json is NULL or the language is not en, de or fr.
 */
AWZ_API awz_status AWZ_CALL awz_einvoice_convert_xml_report(const uint8_t* xml, size_t length, const char* profile, const char* profiles_json, awz_einvoice_syntax syntax, const char* language, int32_t fail_on_loss, uint8_t** out_xml, size_t* out_xml_length, char** out_json, size_t* out_json_length);

/**
 * Lists the e-invoice rule packs the library ships, as JSON: one entry per pack with its
 * identifier, family, version, upstream publication date, the date it applies from, its code lists
 * and its rule settings.
 *
 * As EInvoiceRulePackRegistry.Default.ToJson in .NET. The format is described on the e-invoicing
 * documentation page "Rule packs".
 *
 * @param out_json Receives the JSON, UTF-8, in the format rule_packs_json of
 *    awz_einvoice_report_xml_rule_packs reads. Free it with awz_free.
 * @param out_length Receives the number of bytes, without a terminating NUL; may be NULL.
 * @return AWZ_OK; AWZ_ERROR_INVALID_ARGUMENT when out_json is NULL.
 */
AWZ_API awz_status AWZ_CALL awz_einvoice_rule_packs(char** out_json, size_t* out_length);

/**
 * Checks an invoice XML as awz_einvoice_validate_xml does, with the rule packs you choose: further
 * packs, pins and a date.
 *
 * As EInvoiceXml.Read, then EInvoiceXmlDocument.Validate with EInvoiceValidationOptions, in .NET.
 * With NULL for rule_packs_json, pins and date, the result is the one of awz_einvoice_validate_xml.
 * uncovered_rule_packs names the newer packs the licence does not cover, and rule_pack_notice says
 * so in English.
 *
 * @param xml The invoice XML, in CII, UBL or ebInterface 4.3 to 6.1. The library reads it during
 *    the call. NULL with length 0 is empty XML.
 * @param length The number of bytes.
 * @param profiles_json Further profiles as JSON in the format of awz_einvoice_profiles, UTF-8; NULL
 *    for the shipped profiles only.
 * @param rule_packs_json Further rule packs as JSON in the format of awz_einvoice_rule_packs,
 *    UTF-8; they add to or replace the shipped ones for this call. NULL for the shipped packs only.
 * @param pins Pinned packs, UTF-8: family=pack items, comma-separated, such as "peppol=3.0.21" or
 *    "peppol=peppol-3.0.21,en16931=1.3.16". A pinned pack is used whatever the date. NULL or "" for
 *    none.
 * @param date The date the packs are selected for, UTF-8, in the form yyyy-MM-dd; NULL or "" for
 *    the issue date (BT-2) of the invoice.
 * @param out_json Receives the report as JSON, UTF-8, in the format of awz_einvoice_validate_xml;
 *    rule_packs names the packs used. Free it with awz_free.
 * @param out_length Receives the number of bytes, without the NUL; may be NULL.
 * @return AWZ_OK, also when the invoice breaks rules (valid is then false); AWZ_ERROR_DATA when the
 *    XML is not an invoice the library can read; AWZ_ERROR_INVALID_ARGUMENT when out_json is NULL,
 *    profiles_json or rule_packs_json is not valid, a pin names no pack of its family, or the date
 *    is not valid.
 */
AWZ_API awz_status AWZ_CALL awz_einvoice_validate_xml_rule_packs(const uint8_t* xml, size_t length, const char* profiles_json, const char* rule_packs_json, const char* pins, const char* date, char** out_json, size_t* out_length);

/**
 * Checks an invoice XML and returns the report in English, German or French, as
 * awz_einvoice_report_xml does, with the rule packs you choose: further packs, pins and a date.
 *
 * As EInvoiceXml.Read, EInvoiceXmlDocument.Validate with EInvoiceValidationOptions and
 * EInvoiceReport.Create, in .NET. With NULL for rule_packs_json, pins and date, the report is the
 * one of awz_einvoice_report_xml.
 *
 * @param xml The invoice XML, in CII, UBL or ebInterface 4.3 to 6.1. The library reads it during
 *    the call. NULL with length 0 is empty XML.
 * @param length The number of bytes.
 * @param profiles_json Further profiles as JSON in the format of awz_einvoice_profiles, UTF-8; NULL
 *    for the shipped profiles only.
 * @param rule_packs_json Further rule packs as JSON in the format of awz_einvoice_rule_packs,
 *    UTF-8; NULL for the shipped packs only.
 * @param pins Pinned packs, UTF-8: family=pack items, comma-separated, such as "peppol=3.0.21";
 *    NULL or "" for none.
 * @param date The date the packs are selected for, UTF-8, in the form yyyy-MM-dd; NULL or "" for
 *    the issue date (BT-2) of the invoice.
 * @param language The language of the report, UTF-8: "en", "de" or "fr"; NULL or "" for English.
 * @param out_json Receives the report as JSON, UTF-8, in the format of awz_einvoice_report_xml;
 *    rule_packs names the packs used. Free it with awz_free.
 * @param out_length Receives the number of bytes, without the NUL; may be NULL.
 * @return AWZ_OK, also when the invoice breaks rules (valid is then false); AWZ_ERROR_DATA when the
 *    XML is not an invoice the library can read; AWZ_ERROR_INVALID_ARGUMENT as for
 *    awz_einvoice_validate_xml_rule_packs, or when the language is not en, de or fr.
 */
AWZ_API awz_status AWZ_CALL awz_einvoice_report_xml_rule_packs(const uint8_t* xml, size_t length, const char* profiles_json, const char* rule_packs_json, const char* pins, const char* date, const char* language, char** out_json, size_t* out_length);

/**
 * Converts an invoice XML and returns the conversion report, as awz_einvoice_convert_xml_report
 * does, with the rule packs you choose for the check: further packs, pins and a date.
 *
 * As EInvoiceXml.Read, then EInvoiceConversion.Write with EInvoiceConversionOptions.Validation and
 * EInvoiceReport.ForConversion, in .NET; for an FA(3) or FatturaPA file with the read losses. With
 * NULL for rule_packs_json, pins and date, the XML and the report are those of
 * awz_einvoice_convert_xml_report.
 *
 * @param xml The invoice XML, in CII, UBL or ebInterface 4.3 to 6.1, or a Polish FA(3) or Italian
 *    FatturaPA file (also signed as .xml.p7m). The library reads it during the call. NULL with
 *    length 0 is empty XML.
 * @param length The number of bytes.
 * @param profile The identifier of the profile to write, UTF-8, such as "xrechnung"
 *    (awz_einvoice_profiles lists them); NULL or "" for the profile the XML names, or "en16931" for
 *    an FA(3) or FatturaPA file.
 * @param profiles_json Further profiles as JSON in the format of awz_einvoice_profiles, UTF-8; NULL
 *    for the shipped profiles only.
 * @param rule_packs_json Further rule packs as JSON in the format of awz_einvoice_rule_packs,
 *    UTF-8; NULL for the shipped packs only.
 * @param pins Pinned packs, UTF-8: family=pack items, comma-separated, such as "peppol=3.0.21";
 *    NULL or "" for none.
 * @param date The date the packs are selected for, UTF-8, in the form yyyy-MM-dd; NULL or "" for
 *    the issue date (BT-2) of the invoice.
 * @param syntax The syntax to write: AWZ_EINVOICE_SYNTAX_CII, AWZ_EINVOICE_SYNTAX_UBL or
 *    AWZ_EINVOICE_SYNTAX_EBINTERFACE.
 * @param language The language of the report, UTF-8: "en", "de" or "fr"; NULL or "" for English.
 * @param fail_on_loss Non-zero to fail with AWZ_ERROR_CONFORMANCE when the target cannot carry
 *    every term of the invoice.
 * @param out_xml Receives the new XML, UTF-8. Free it with awz_free.
 * @param out_xml_length Receives the number of bytes of the XML.
 * @param out_json Receives the report as JSON, UTF-8, in the format of
 *    awz_einvoice_convert_xml_report; rule_packs names the packs used. Free it with awz_free.
 * @param out_json_length Receives the number of bytes of the report, without the NUL; may be NULL.
 * @return The results of awz_einvoice_convert_xml_report; AWZ_ERROR_INVALID_ARGUMENT also when
 *    rule_packs_json is not valid, a pin names no pack of its family, or the date is not valid.
 */
AWZ_API awz_status AWZ_CALL awz_einvoice_convert_xml_report_rule_packs(const uint8_t* xml, size_t length, const char* profile, const char* profiles_json, const char* rule_packs_json, const char* pins, const char* date, awz_einvoice_syntax syntax, const char* language, int32_t fail_on_loss, uint8_t** out_xml, size_t* out_xml_length, char** out_json, size_t* out_json_length);

/**
 * Checks an invoice for the mandatory data of § 14 (4) UStG that its structured part lacks.
 *
 * As InvoiceJson.Read, then GermanyInvoices.CheckMandatoryData, in .NET. The check is an aid: it
 * reports the data German law needs for the deduction of input VAT, not whether a value is right.
 *
 * @param invoice_json The invoice in the EN 16931 JSON form, UTF-8, as for awz_einvoice_write_json;
 *    the result of awz_einvoice_read_xml works too.
 * @param language The language of the text of each finding, UTF-8: "en", "de" or "fr"; NULL or ""
 *    for English.
 * @param out_json Receives the result as JSON, UTF-8: result ("germany-check"), version, language,
 *    complete and findings, each with provision, terms, text, german, english and french. Free it
 *    with awz_free.
 * @param out_length Receives the number of bytes, without the NUL; may be NULL.
 * @return AWZ_OK, also when data is missing (complete is then false); AWZ_ERROR_DATA when the JSON
 *    is not a valid invoice; AWZ_ERROR_INVALID_ARGUMENT when invoice_json or out_json is NULL or
 *    the language is not en, de or fr; AWZ_ERROR_LICENSE without an e-invoicing licence.
 */
AWZ_API awz_status AWZ_CALL awz_einvoice_germany_check(const char* invoice_json, const char* language, char** out_json, size_t* out_length);

/**
 * Turns an invoice into a final invoice that deducts partial payments: the total in the paid amount
 * (BT-113), the details in a note (BT-22).
 *
 * As GermanyInvoices.WithPartialPayments, then InvoiceJson.ToJson, in .NET. Pass the result to
 * awz_einvoice_write_json_profile to write the XRechnung or ZUGFeRD file.
 *
 * @param invoice_json The final invoice in the EN 16931 JSON form, UTF-8, with every line of the
 *    whole supply.
 * @param payments_json The partial payments as a JSON array, UTF-8: each with invoiceNumber,
 *    issueDate (yyyy-MM-dd), netAmount, vatRate and vatAmount.
 * @param out_json Receives the final invoice in the EN 16931 JSON form, UTF-8. Free it with
 *    awz_free.
 * @param out_length Receives the number of bytes, without the NUL; may be NULL.
 * @return AWZ_OK; AWZ_ERROR_DATA when a JSON is not valid; AWZ_ERROR_INVALID_ARGUMENT when an
 *    argument is NULL, no payment is given or a payment has no invoice number; AWZ_ERROR_LICENSE
 *    without an e-invoicing licence.
 */
AWZ_API awz_status AWZ_CALL awz_einvoice_germany_partial_payments(const char* invoice_json, const char* payments_json, char** out_json, size_t* out_length);

/**
 * Turns an invoice into a gross-price invoice: one total line per VAT category, the items in an
 * embedded list.
 *
 * As GermanyInvoices.WithGrossPriceTotals, then InvoiceJson.ToJson, in .NET.
 *
 * @param invoice_json The invoice in the EN 16931 JSON form, UTF-8; its lines are replaced by the
 *    total lines.
 * @param items_json The items as JSON, UTF-8: listReference, items (each with name, quantity,
 *    unitCode, grossUnitPrice and vat, an object with category and rate) and optionally itemList,
 *    the list to embed (fileName, mimeType and data in Base64); without it a CSV list is embedded.
 * @param out_json Receives the invoice in the EN 16931 JSON form, UTF-8. Free it with awz_free.
 * @param out_length Receives the number of bytes, without the NUL; may be NULL.
 * @return AWZ_OK; AWZ_ERROR_DATA when a JSON is not valid; AWZ_ERROR_INVALID_ARGUMENT when an
 *    argument is NULL, no item is given, an item has no name or unit, or the list reference is
 *    blank; AWZ_ERROR_LICENSE without an e-invoicing licence.
 */
AWZ_API awz_status AWZ_CALL awz_einvoice_germany_gross_prices(const char* invoice_json, const char* items_json, char** out_json, size_t* out_length);

/**
 * Writes a French e-reporting transmission of block 10.1 (Flux 10): the invoices of international
 * business-to-business operations.
 *
 * As FranceEReporting.WriteTransactions in .NET; the same JSON gives the same bytes on every
 * platform and in every binding.
 *
 * @param header_json The header and the period as JSON, UTF-8: id, issuedAt (with its offset),
 *    platformId, platformName, declarantSiren, declarantName, declarantRole ("seller" or "buyer"),
 *    periodStart and periodEnd, and optionally name, type ("initial" or "replacement"),
 *    platformAddress, declarantAddress and validate (true by default).
 * @param invoices_json The invoices as a JSON array, UTF-8, each in the EN 16931 JSON form with its
 *    French billing frame (BT-23).
 * @param out_xml Receives the XML, UTF-8. Free it with awz_free.
 * @param out_length Receives the number of bytes.
 * @return AWZ_OK; AWZ_ERROR_DATA when a JSON is not valid; AWZ_ERROR_CONFORMANCE when a rule of
 *    Annex 7 fails, with the rules in the message; AWZ_ERROR_INVALID_ARGUMENT when an argument is
 *    NULL or a text has a character XML 1.0 cannot carry; AWZ_ERROR_LICENSE without an e-invoicing
 *    licence.
 */
AWZ_API awz_status AWZ_CALL awz_einvoice_france_ereporting_transactions(const char* header_json, const char* invoices_json, uint8_t** out_xml, size_t* out_length);

/**
 * Writes a French e-reporting transmission of block 10.2 (Flux 10): the payments received for
 * invoices.
 *
 * As FranceEReporting.Payment and FranceEReporting.WritePayments in .NET.
 *
 * @param header_json The header and the period as JSON, UTF-8, as for
 *    awz_einvoice_france_ereporting_transactions.
 * @param payments_json The payments as a JSON array, UTF-8: each with invoiceNumber,
 *    invoiceIssueDate, paymentDate and amounts (each with rate and amount), or with invoice (the EN
 *    16931 JSON form), paymentDate and amount, which is split over the VAT rates of the invoice.
 * @param out_xml Receives the XML, UTF-8. Free it with awz_free.
 * @param out_length Receives the number of bytes.
 * @return AWZ_OK; AWZ_ERROR_DATA when a JSON is not valid; AWZ_ERROR_CONFORMANCE when a rule of
 *    Annex 7 fails; AWZ_ERROR_INVALID_ARGUMENT when an argument is NULL, a payment has no amount or
 *    cannot be split; AWZ_ERROR_LICENSE without an e-invoicing licence.
 */
AWZ_API awz_status AWZ_CALL awz_einvoice_france_ereporting_payments(const char* header_json, const char* payments_json, uint8_t** out_xml, size_t* out_length);

/**
 * Checks a French e-reporting transmission (Flux 10) against the rules of Annex 7.
 *
 * As FranceEReporting.Validate in .NET, with the rule codes of the annex, such as G1.05.
 *
 * @param xml The UTF-8 XML. The library reads it during the call. NULL with length 0 is empty XML.
 * @param length The number of bytes.
 * @param language The language of the rule texts, UTF-8: "en", "de" or "fr"; NULL or "" for
 *    English.
 * @param out_json Receives the result as JSON, UTF-8: result ("ereporting-check"), version,
 *    language, valid, errors, warnings and violations, each with rule, severity, text, message and
 *    message_localized. Free it with awz_free.
 * @param out_length Receives the number of bytes, without the NUL; may be NULL.
 * @return AWZ_OK, also when the file breaks rules (valid is then false); AWZ_ERROR_DATA when the
 *    XML is not well-formed; AWZ_ERROR_INVALID_ARGUMENT when out_json is NULL or the language is
 *    not en, de or fr; AWZ_ERROR_LICENSE without an e-invoicing licence.
 */
AWZ_API awz_status AWZ_CALL awz_einvoice_france_ereporting_check(const uint8_t* xml, size_t length, const char* language, char** out_json, size_t* out_length);

/**
 * Writes a Facturae 3.2.2 invoice from invoice data in the EN 16931 JSON form.
 *
 * As Facturae.Write in .NET. The writer does not sign: FACe accepts only files with the XAdES-EPES
 * signature of the Facturae policy.
 *
 * @param invoice_json The invoice in the EN 16931 JSON form, UTF-8.
 * @param options_json The Facturae data the invoice model does not carry, as JSON, UTF-8: language,
 *    seriesCode, buyerCentres (code, role and name; the role is "accounting-office",
 *    "managing-body", "processing-unit" or "proposing-body"), withheldTaxes (taxTypeCode, rate,
 *    taxableBase and amount), correctionReasonCode and exchangeRateDate, each optional. NULL for
 *    the defaults.
 * @param out_xml Receives the XML, UTF-8, unsigned. Free it with awz_free.
 * @param out_length Receives the number of bytes.
 * @return AWZ_OK; AWZ_ERROR_DATA when a JSON is not valid; AWZ_ERROR_CONFORMANCE when an EN 16931
 *    or Facturae rule fails, with the rules in the message; AWZ_ERROR_INVALID_ARGUMENT when
 *    invoice_json or out_xml is NULL or a text has a character XML 1.0 cannot carry;
 *    AWZ_ERROR_LICENSE without an e-invoicing licence.
 */
AWZ_API awz_status AWZ_CALL awz_einvoice_facturae_write(const char* invoice_json, const char* options_json, uint8_t** out_xml, size_t* out_length);

/**
 * Reads a Facturae file of version 3.2, 3.2.1 or 3.2.2, signed or not, with every invoice in it.
 *
 * As Facturae.Read in .NET. The reader reports a signature in signed but does not check it.
 *
 * @param xml The UTF-8 XML. The library reads it during the call. NULL with length 0 is empty XML.
 * @param length The number of bytes.
 * @param out_json Receives the result as JSON, UTF-8: result ("facturae-read"), version,
 *    facturaeVersion, signed, buyerCentres and invoices, each with invoice (the EN 16931 JSON
 *    form), withheldTaxes, executableAmount and, when the file has one, exchangeRateDate. Free it
 *    with awz_free.
 * @param out_length Receives the number of bytes, without the NUL; may be NULL.
 * @return AWZ_OK; AWZ_ERROR_DATA when the XML is not a Facturae file the library can read;
 *    AWZ_ERROR_INVALID_ARGUMENT when out_json is NULL; AWZ_ERROR_LICENSE without an e-invoicing
 *    licence.
 */
AWZ_API awz_status AWZ_CALL awz_einvoice_facturae_read(const uint8_t* xml, size_t length, char** out_json, size_t* out_length);

/**
 * Reads a Portuguese PDF invoice: the fiscal QR code with its ATCUD, the attached e-invoice and the
 * differences between them.
 *
 * As PortugalInvoices.Read in .NET. The invoice comes from the attached e-invoice when there is
 * one, otherwise from the QR code.
 *
 * @param pdf The PDF file. The library reads it during the call.
 * @param length The number of bytes.
 * @param out_json Receives the result as JSON, UTF-8: result ("portugal-read"), version, atcud,
 *    fiscalQr (payload and fields, or null), einvoice (fileName, relationship and profileId, or
 *    null), invoice (the EN 16931 JSON form, or null), consistent and problems, the English texts
 *    of .NET. Free it with awz_free.
 * @param out_length Receives the number of bytes, without the NUL; may be NULL.
 * @return AWZ_OK, also when the PDF has problems (consistent is then false); AWZ_ERROR_PDF when the
 *    PDF cannot be read; AWZ_ERROR_DATA when an attachment with an e-invoice file name is not a
 *    readable invoice; AWZ_ERROR_INVALID_ARGUMENT when pdf or out_json is NULL; AWZ_ERROR_LICENSE
 *    without an e-invoicing licence.
 */
AWZ_API awz_status AWZ_CALL awz_einvoice_portugal_read(const uint8_t* pdf, size_t length, char** out_json, size_t* out_length);

/**
 * Compares an invoice with the Portuguese fiscal QR code printed on it.
 *
 * As PortugalFiscalQr.Parse, then PortugalInvoices.Compare, in .NET.
 *
 * @param invoice_json The invoice in the EN 16931 JSON form, UTF-8.
 * @param qr_payload The payload of the fiscal QR code, UTF-8, such as "A:123456789*B:999999990*…".
 * @param out_json Receives the result as JSON, UTF-8: result ("portugal-compare"), version, atcud,
 *    consistent and problems, one English text of .NET per field that differs. Free it with
 *    awz_free.
 * @param out_length Receives the number of bytes, without the NUL; may be NULL.
 * @return AWZ_OK, also when fields differ; AWZ_ERROR_DATA when the JSON is not a valid invoice;
 *    AWZ_ERROR_INVALID_ARGUMENT when an argument is NULL or the payload is no valid fiscal QR code,
 *    with its problems in the message; AWZ_ERROR_LICENSE without an e-invoicing licence.
 */
AWZ_API awz_status AWZ_CALL awz_einvoice_portugal_compare(const char* invoice_json, const char* qr_payload, char** out_json, size_t* out_length);

/**
 * Makes a document of the industrial add-on packages (logistics, trade, chemicals, medical,
 * aviation, conformity) from its data as JSON.
 *
 * As the Create and ToPdf methods of the document in .NET, such as
 * CommercialInvoice.Create(TradeShipment.FromJson(json)).ToPdf(). A trial licence marks each page
 * with a visible TEST label, as in .NET.
 *
 * @param kind The document, UTF-8, as package/document: "logistics/transport-labels",
 *    "logistics/logistic-labels" and "logistics/shipment-document" (the logistics shipment JSON,
 *    schema logistics-shipment-1); "logistics/retail-carton-label", "logistics/retail-zone-label"
 *    and "logistics/vda-4902-goods-tag" (the label data, schemas retail-carton-label-1,
 *    retail-zone-label-1 and vda-4902-goods-tag-1); "trade/commercial-invoice",
 *    "trade/pro-forma-invoice", "trade/packing-list", "trade/delivery-note", "trade/bill-of-lading"
 *    and "trade/cmr" (the trade shipment JSON, schema trade-shipment-1);
 *    "chemicals/safety-data-sheet" (the JSON of SafetyDataSheetJson); "chemicals/ghs-label",
 *    "chemicals/fold-out-label", "chemicals/dangerous-goods-document",
 *    "chemicals/instructions-in-writing", "chemicals/multimodal-dangerous-goods-form",
 *    "chemicals/us-shipping-paper" and "chemicals/package-label-sheet"; "medical/udi-label" and
 *    "medical/medical-device-label"; "aviation/easa-form-1", "aviation/faa-8130-3" and
 *    "aviation/part-label"; "conformity/eu-declaration-of-conformity",
 *    "conformity/declaration-of-performance", "conformity/inspection-certificate",
 *    "conformity/calibration-certificate" and "conformity/part-approval-report" (the JSON that
 *    ToJson of the document writes); "conformity/battery-passport-label";
 *    "conformity/digital-calibration-certificate" (the XML of the certificate, PTB schema 3.3.0 or
 *    3.4.0).
 * @param data_json The data as JSON, UTF-8; the XML of the certificate for
 *    "conformity/digital-calibration-certificate", UTF-8 too: its XML declaration names no encoding
 *    or names UTF-8 (a declared ISO-8859-1 or UTF-16 does not match the bytes). The chemicals (but
 *    the safety data sheet), medical, aviation and battery data and the retail and VDA 4902 labels
 *    are the .NET record with camelCase names and enums by name. A member the record does not have,
 *    a member given twice and an enum given as a number are data errors. The JSON form has no fonts
 *    and no label printer: the documents print in the built-in fonts.
 * @param options_json The options as a JSON object, UTF-8; NULL for the defaults. The trade
 *    documents take the JSON of TradeOptions.FromJson, such as {"language":"german"}. The logistics
 *    labels take {"format":"A5"}, a label format by name (A6, A5, 4x6, 6x8, A5 landscape, ...). The
 *    other documents take no options: pass NULL.
 * @param out_pdf Receives the PDF file. Free it with awz_free.
 * @param out_length Receives the number of bytes.
 * @return AWZ_OK; AWZ_ERROR_DATA when the data or the trade options are not valid JSON or do not
 *    have their shape, or the data has problems, such as a label that does not fit its format (the
 *    message names each field), or the XML is not a digital calibration certificate;
 *    AWZ_ERROR_INVALID_ARGUMENT when kind, data_json, out_pdf or out_length is NULL, the kind is
 *    unknown, a logistics option is not valid, a document that takes no options gets some, or the
 *    document rejects a value of the data as out of range when it creates the PDF (as
 *    ArgumentException in .NET; the message names the value); AWZ_ERROR_LICENSE without a licence
 *    that includes the industrial add-ons.
 */
AWZ_API awz_status AWZ_CALL awz_industrial_pdf(const char* kind, const char* data_json, const char* options_json, uint8_t** out_pdf, size_t* out_length);

/**
 * Reads an invoice status message and returns it as JSON with its syntax.
 *
 * As InvoiceStatusXml.Read, then InvoiceStatusJson.ToJson, in .NET. kind is the root element of an
 * SDI notification (such as NotificaScarto) or the customization identifier of a Peppol message.
 * awz_einvoice_status_write reads the message member back.
 *
 * @param xml The status XML: a Peppol ApplicationResponse, a CDAR message, an SDI notification, a
 *    Spanish status message or a Croatian e-reporting request. Of a Croatian request with several
 *    records, or a Spanish message with several document responses, the first is read;
 *    awz_einvoice_status_read_all reads them all. The library reads it during the call. NULL with
 *    length 0 is empty XML.
 * @param length The number of bytes.
 * @param out_json Receives the JSON, UTF-8: syntax ("peppol-invoice-response", "cdar", "sdi",
 *    "peppol-mlr", "spain-ubl" or "croatia-ereporting"), kind and message, the message in the form
 *    of the schema invoice-status-1.schema.json. Free it with awz_free.
 * @param out_length Receives the number of bytes, without the NUL; may be NULL.
 * @return AWZ_OK; AWZ_ERROR_DATA when the XML is not a status message the library can read;
 *    AWZ_ERROR_INVALID_ARGUMENT when out_json is NULL; AWZ_ERROR_LICENSE without an e-invoicing
 *    licence.
 */
AWZ_API awz_status AWZ_CALL awz_einvoice_status_read(const uint8_t* xml, size_t length, char** out_json, size_t* out_length);

/**
 * Reads every record of an invoice status message and returns them as a JSON array.
 *
 * As InvoiceStatusXml.ReadAll, then InvoiceStatusJson.ToJson for each record, in .NET. The array
 * adds no white space: "[", the records separated by ",", then "]". Its first item is the JSON of
 * awz_einvoice_status_read, byte for byte.
 *
 * @param xml The status XML, as for awz_einvoice_status_read. A Croatian e-reporting request can
 *    hold up to 100 records; every other status message holds one. The library reads it during the
 *    call. NULL with length 0 is empty XML.
 * @param length The number of bytes.
 * @param out_json Receives the JSON, UTF-8: an array with one object per record, in the order of
 *    the file. Each object is the JSON that awz_einvoice_status_read returns for one record. Free
 *    it with awz_free.
 * @param out_length Receives the number of bytes, without the NUL; may be NULL.
 * @return The results of awz_einvoice_status_read.
 */
AWZ_API awz_status AWZ_CALL awz_einvoice_status_read_all(const uint8_t* xml, size_t length, char** out_json, size_t* out_length);

/**
 * Writes an invoice status message from its JSON form in a syntax.
 *
 * As InvoiceStatusJson.Read, then InvoiceStatusXml.Write, in .NET. A syntax that cannot carry a
 * field drops it; awz_einvoice_status_convert reports what was dropped.
 *
 * @param json The message as JSON, UTF-8, in the form of invoice-status-1.schema.json; an object
 *    with a message member, as awz_einvoice_status_read returns it, works too.
 * @param syntax The syntax to write, UTF-8: "peppol-invoice-response", "cdar", "sdi", "spain-ubl"
 *    or "croatia-ereporting".
 * @param out_xml Receives the XML, UTF-8. Free it with awz_free.
 * @param out_length Receives the number of bytes.
 * @return AWZ_OK; AWZ_ERROR_DATA when the JSON is not valid or a property has the wrong type or
 *    value, with each one in the message; AWZ_ERROR_INVALID_ARGUMENT when json, syntax or out_xml
 *    is NULL, the syntax is unknown or read only ("peppol-mlr"), the syntax has no code for the
 *    status, or a field the syntax requires is missing or outside the limits of the syntax (an SDI
 *    identifier of more than 12 digits, for example); AWZ_ERROR_LICENSE without an e-invoicing
 *    licence.
 */
AWZ_API awz_status AWZ_CALL awz_einvoice_status_write(const char* json, const char* syntax, uint8_t** out_xml, size_t* out_length);

/**
 * Writes several invoice statuses in one message from a JSON array: a Spanish message or a Croatian
 * request.
 *
 * As InvoiceStatusJson.Read for each item, then InvoiceStatusXml.WriteAll, in .NET.
 *
 * @param json The statuses as a JSON array, UTF-8, one object per status in the form of
 *    invoice-status-1.schema.json (an object with a message member, as awz_einvoice_status_read_all
 *    returns it, works too).
 * @param syntax The syntax to write, UTF-8: "spain-ubl" or "croatia-ereporting"; any syntax of
 *    awz_einvoice_status_write for an array of one status.
 * @param out_xml Receives the XML, UTF-8. Free it with awz_free.
 * @param out_length Receives the number of bytes.
 * @return AWZ_OK; AWZ_ERROR_DATA when the JSON is not an array of valid statuses, with the path of
 *    each problem in the message; AWZ_ERROR_INVALID_ARGUMENT when json, syntax or out_xml is NULL,
 *    the array is empty or holds more than 100 statuses, the syntax carries one status per message,
 *    the statuses differ in their header fields, a Spanish message mixes buyer and seller statuses
 *    or repeats an action on one invoice, a Croatian request mixes payment and rejection reports,
 *    or a status misses a field as for awz_einvoice_status_write; AWZ_ERROR_LICENSE without an
 *    e-invoicing licence.
 */
AWZ_API awz_status AWZ_CALL awz_einvoice_status_write_all(const char* json, const char* syntax, uint8_t** out_xml, size_t* out_length);

/**
 * Reads an invoice status message, writes it in another syntax and reports what the target cannot
 * carry, in English, German or French.
 *
 * As InvoiceStatusXml.Read, InvoiceStatusXml.Losses and InvoiceStatusXml.Write (the bytes of
 * InvoiceStatusXml.Convert), in .NET. Use it to answer a CDAR message of a French platform on
 * Peppol, or to pass an SDI outcome on as CDAR. Every binding and the command line return the same
 * XML and report.
 *
 * @param xml The status XML, as for awz_einvoice_status_read. NULL with length 0 is empty XML.
 * @param length The number of bytes.
 * @param syntax The syntax to write, UTF-8: "peppol-invoice-response", "cdar", "sdi", "spain-ubl"
 *    or "croatia-ereporting".
 * @param language The language of the report, UTF-8: "en", "de" or "fr", also with a region such as
 *    "fr-BE"; NULL or "" for English.
 * @param out_xml Receives the XML in the target syntax, UTF-8. Free it with awz_free.
 * @param out_xml_length Receives the number of bytes of the XML.
 * @param out_json Receives the report as JSON, UTF-8: report ("status-conversion"), version (1),
 *    language, source, target, lossless and losses, one sentence per dropped or changed field. NULL
 *    when the report is not needed. Free it with awz_free.
 * @param out_json_length Receives the number of bytes of the report, without the NUL; may be NULL.
 * @return AWZ_OK; AWZ_ERROR_DATA when the XML is not a status message the library can read;
 *    AWZ_ERROR_INVALID_ARGUMENT as for awz_einvoice_status_write, or when the language is not en,
 *    de or fr; AWZ_ERROR_LICENSE without an e-invoicing licence.
 */
AWZ_API awz_status AWZ_CALL awz_einvoice_status_convert(const uint8_t* xml, size_t length, const char* syntax, const char* language, uint8_t** out_xml, size_t* out_xml_length, char** out_json, size_t* out_json_length);

/**
 * Reads the answer to a status call: of the Croatian Tax Administration to an e-reporting request,
 * or of the Spanish SPFE (a UBL DocumentStatus).
 *
 * As InvoiceStatusXml.ReadCroatianResponse, or SpainSpfe.ReadDocumentStatus when the XML is no
 * Croatian answer, in .NET. The answers are no status messages, so awz_einvoice_status_read does
 * not read them.
 *
 * @param xml The answer XML, on its own or in its SOAP envelope: EvidentirajNaplatuOdgovor,
 *    EvidentirajOdbijanjeOdgovor or EvidentirajIsporukuZaKojuNijeIzdanERacunOdgovor of the Croatian
 *    Tax Administration, or the DocumentStatus of the SPFE. The library reads it during the call.
 *    NULL with length 0 is empty XML.
 * @param length The number of bytes.
 * @param out_json Receives the JSON, UTF-8. A Croatian answer: syntax ("croatia-ereporting"), kind
 *    (the root element), responseId, sentAt, requestId, accepted and error (code, recordNumber and
 *    description, or null). An SPFE answer: syntax ("spain-spfe"), kind ("DocumentStatus"), id,
 *    issueDate, code ("200", "406" or "400"), description, allAccepted and documents, one object
 *    per invoice with invoiceNumber, issueDate, issuerNif, statusCode, description, uniqueId and
 *    locator. A missing value is null. Free it with awz_free.
 * @param out_length Receives the number of bytes, without the NUL; may be NULL.
 * @return AWZ_OK; AWZ_ERROR_DATA when the XML is neither answer, with the reason of both readers in
 *    the message; AWZ_ERROR_INVALID_ARGUMENT when out_json is NULL; AWZ_ERROR_LICENSE without an
 *    e-invoicing licence.
 */
AWZ_API awz_status AWZ_CALL awz_einvoice_status_read_answer(const uint8_t* xml, size_t length, char** out_json, size_t* out_length);

/**
 * Writes the SOAP envelope with the ebXML Messaging header of a call to a status service of the
 * Spanish SPFE.
 *
 * As SpainSpfe.WriteHeader in .NET. Send the envelope with the status message of
 * awz_einvoice_status_write or awz_einvoice_status_write_all ("spain-ubl") attached; the SOAP
 * transport and the qualified certificate stay with the caller. The frame is a preview until the
 * AEAT publishes the sections on the status services.
 *
 * @param json The header as a JSON object, UTF-8: timestamp (ISO 8601 with its offset, written in
 *    UTC with milliseconds), messageId, senderNif (the tax number of the sender), action
 *    ("customer-party" for the buyer's payment and rejection, "supplier-party" for the seller's
 *    collection and non-payment), conversationId and payloadName (the content identifier of the
 *    attached status message, without cid:, such as "Pagar.xml").
 * @param out_xml Receives the XML of the envelope, UTF-8; its body is empty. Free it with awz_free.
 * @param out_length Receives the number of bytes.
 * @return AWZ_OK; AWZ_ERROR_DATA when the JSON is not an object, or a property is missing or has
 *    the wrong type or value, with each one in the message; AWZ_ERROR_INVALID_ARGUMENT when json or
 *    out_xml is NULL, or the message identifier, the sender, the conversation or the payload name
 *    is empty; AWZ_ERROR_LICENSE without an e-invoicing licence.
 */
AWZ_API awz_status AWZ_CALL awz_einvoice_status_write_spfe_header(const char* json, uint8_t** out_xml, size_t* out_length);

/**
 * Reads an invoice XML and returns its readable view as a PDF/A-3 file that is also PDF/UA-1, in
 * the built-in layout or in an AXT template of your own.
 *
 * As EInvoiceXml.Read and InvoiceView.Compose(document, options) in .NET, or with a template
 * InvoiceView.Compose(xml, axtTemplate, options). The received XML is always attached with the
 * relationship Source under sourceXmlFileName, and the supporting documents with Supplement. The
 * file is a readable view, not an invoice: it carries no Factur-X or ZUGFeRD metadata.
 *
 * @param xml The invoice XML, in CII, UBL or ebInterface 4.3 to 6.1. The library reads it during
 *    the call. NULL with length 0 is empty XML.
 * @param length The number of bytes.
 * @param tmpl The template from awz_template_parse or a sibling, which binds the data of
 *    awz_einvoice_view_data; NULL for the built-in layout. A template that declares einvoice="…" on
 *    its root is refused.
 * @param options_json The options as a JSON object, UTF-8; NULL for the defaults:
 *    {"language":"en","showTermIds":true,"embedAttachments":true,"sourceXmlFileName":"invoice.xml","pdfa":"pdfa-3a","validate":false,"conversionNotes":[]}.
 *    language is "en", "de", "fr", "it" or "ar", also with a region such as "de-AT". pdfa is
 *    "pdfa-3a", "pdfa-3b" or "pdfa-3u". validate adds the check of the XML as a validation report.
 *    conversionNotes adds notes to the warnings of the reader.
 * @param font A TrueType or OpenType font, embedded as a subset. The built-in layout is set in it,
 *    so it needs one, since PDF/A embeds every font. A template sets its own fonts; this font is
 *    embedded for each standard face it still uses. font_length 0 for none. The library reads it
 *    during the call.
 * @param font_length The number of bytes of the font.
 * @param out_pdf Receives the PDF. Free it with awz_free.
 * @param out_length Receives the number of bytes of the PDF.
 * @return AWZ_OK; AWZ_ERROR_DATA when the XML is not an invoice the library can read, or the
 *    options are not valid JSON; AWZ_ERROR_INVALID_ARGUMENT when out_pdf or out_length is NULL, the
 *    built-in layout has no font, the font is not a font, an option is not valid, sourceXmlFileName
 *    is the attachment name of a hybrid e-invoice (such as factur-x.xml), or the template declares
 *    einvoice="…"; AWZ_ERROR_TEMPLATE when the template does not render on the data;
 *    AWZ_ERROR_CONFORMANCE when the file does not meet PDF/A or PDF/UA, such as a template with a
 *    standard face and no font; AWZ_ERROR_LICENSE without an e-invoicing licence.
 */
AWZ_API awz_status AWZ_CALL awz_einvoice_view_pdf(const uint8_t* xml, size_t length, awz_template* tmpl, const char* options_json, const uint8_t* font, size_t font_length, uint8_t** out_pdf, size_t* out_length);

/**
 * Reads an invoice XML and returns its readable view as one HTML page, with the styles inline and
 * no scripts.
 *
 * As EInvoiceXml.Read and InvoiceView.ToHtml(document, options) in .NET. The supporting documents
 * become download links with a data: URL, unless embedAttachments is false.
 *
 * @param xml The invoice XML, in CII, UBL or ebInterface 4.3 to 6.1. The library reads it during
 *    the call. NULL with length 0 is empty XML.
 * @param length The number of bytes.
 * @param options_json The options as a JSON object, UTF-8, as for awz_einvoice_view_pdf; NULL for
 *    the defaults. The HTML page does not use pdfa and sourceXmlFileName.
 * @param out_html Receives the HTML, NUL-terminated UTF-8. Every value is escaped. Free it with
 *    awz_free.
 * @param out_length Receives the number of bytes, without the NUL; may be NULL.
 * @return AWZ_OK; AWZ_ERROR_DATA when the XML is not an invoice the library can read, or the
 *    options are not valid JSON; AWZ_ERROR_INVALID_ARGUMENT when out_html is NULL or an option is
 *    not valid; AWZ_ERROR_LICENSE without an e-invoicing licence.
 */
AWZ_API awz_status AWZ_CALL awz_einvoice_view_html(const uint8_t* xml, size_t length, const char* options_json, char** out_html, size_t* out_length);

/**
 * Reads an invoice XML and returns the data an AXT template of the view binds, as JSON.
 *
 * As EInvoiceXml.Read, InvoiceView.Describe and InvoiceViewTemplateData.ToJson in .NET. Use it to
 * preview a template of the view with awz_template_render, or to show the view in a layout of your
 * own. The attachments list each file with its size, without its content.
 *
 * @param xml The invoice XML, in CII, UBL or ebInterface 4.3 to 6.1. The library reads it during
 *    the call. NULL with length 0 is empty XML.
 * @param length The number of bytes.
 * @param options_json The options as a JSON object, UTF-8, as for awz_einvoice_view_pdf; NULL for
 *    the defaults. The data does not use pdfa.
 * @param out_json Receives the data as JSON, NUL-terminated UTF-8, in the form of
 *    invoice-view-1.schema.json: language, languageTag, rightToLeft, number, title, subtitle,
 *    footer, showTermIds, sections, allSections, lineColumns, lineHead, lines, hasLines and
 *    attachments. Free it with awz_free.
 * @param out_length Receives the number of bytes, without the NUL; may be NULL.
 * @return AWZ_OK; AWZ_ERROR_DATA when the XML is not an invoice the library can read, or the
 *    options are not valid JSON; AWZ_ERROR_INVALID_ARGUMENT when out_json is NULL or an option is
 *    not valid; AWZ_ERROR_LICENSE without an e-invoicing licence.
 */
AWZ_API awz_status AWZ_CALL awz_einvoice_view_data(const uint8_t* xml, size_t length, const char* options_json, char** out_json, size_t* out_length);

/**
 * Returns the stable ABI version of the loaded library, AWZ_ABI_VERSION when it matches this
 * header.
 *
 * Compare it with AWZ_ABI_VERSION once after loading the library, to catch a header and library
 * that do not belong together. Stable functions and structs keep their meaning for as long as this
 * number stays the same.
 *
 * @return The ABI version.
 */
AWZ_API uint32_t AWZ_CALL awz_abi_version(void);

/**
 * Returns the version of the library, such as 1.2.0.
 *
 * @return A NUL-terminated UTF-8 string owned by the library, never NULL. Do not free it; it stays
 *    valid while the library is loaded. It is empty only when memory ran out on the first call.
 */
AWZ_API const char* AWZ_CALL awz_version(void);

/**
 * Returns the message of the last failed call on the calling thread.
 *
 * Each thread has its own last error, so it is safe to read after a call on the same thread while
 * other threads use the library. The awz_*_free functions keep it unless their handle is not valid,
 * so a finalizer that frees another handle does not lose the message.
 *
 * @return A NUL-terminated UTF-8 string owned by the library, empty when the last call that can
 *    fail succeeded; the free functions keep it. Never NULL. Do not free it; it stays valid until
 *    the same thread calls a function that can fail.
 */
AWZ_API const char* AWZ_CALL awz_last_error_message(void);

/**
 * Returns the name of a status code, such as AWZ_ERROR_TEMPLATE.
 *
 * @param status The status.
 * @return A NUL-terminated string in static memory; AWZ_ERROR_UNKNOWN for a value this library does
 *    not define. Do not free it.
 */
AWZ_API const char* AWZ_CALL awz_status_name(awz_status status);

/**
 * Frees a block the library returned: PDF bytes, extracted text or JSON.
 *
 * Use it only for blocks the library allocated, once each; handles have their own free functions.
 *
 * @param block The block, or NULL (then nothing happens).
 */
AWZ_API void AWZ_CALL awz_free(void* block);

/**
 * Returns the number of live handles in the process: templates, documents, builders, pages,
 * elements and signing batches that were created and not freed yet.
 *
 * A diagnostic for leak tests: read the count, create and free many objects, then check that the
 * count is back where it was. It counts handles only, not the blocks that awz_free releases. Other
 * threads that use the library change the count, so compare it only while no other thread creates
 * or frees handles. The call cannot fail and keeps the last error.
 *
 * @return The number of live handles, 0 when every handle was freed. Pages and elements count until
 *    their builder is freed.
 */
AWZ_API size_t AWZ_CALL awz_live_handle_count(void);

/**
 * Registers the Awazira.PDF licence. Call it before the first licensed call; a later call replaces
 * the licence.
 *
 * As AwaziraLicense.Register in .NET. The check is offline: nothing is sent anywhere. A licence
 * registered here comes before the environment variables AWAZIRA_PDF_LICENSE and
 * AWAZIRA_PDF_LICENSE_FILE. A locked feature called without a valid licence returns
 * AWZ_ERROR_LICENSE. Use awz_license_status for the details.
 *
 * @param licence The licence file: its bytes, or its text, or the same as one Base64 line. The
 *    library copies it.
 * @param length The number of bytes.
 * @return AWZ_OK when the licence is valid; AWZ_ERROR_LICENSE when it is rejected, with the reason
 *    in the message (the rejected licence is still the one in use, as in .NET);
 *    AWZ_ERROR_INVALID_ARGUMENT when licence is NULL or length is 2 GB or more.
 */
AWZ_API awz_status AWZ_CALL awz_license_register(const uint8_t* licence, size_t length);

/**
 * Returns the licence in use: who it is issued to, what it covers, and why it is rejected if it is.
 *
 * As License.Current in .NET. Use it for a health check or a status page.
 *
 * @param out_json Receives a JSON object, NUL-terminated UTF-8, with the keys valid (true or
 *    false), kind (none, commercial, trial, developer, open-source, small-company or research),
 *    source (none, code, environment-variable, environment-file or replacement), id, fingerprint,
 *    licensee, project (null, or an object with name, repository and license), features (the
 *    licence keys, such as "pdfa"), app_id (null, or the app id an OEM licence names),
 *    app_identities (the signed applications the licence is bound to, each an object with kind and
 *    value, or an empty array), delivered_releases (the release lines a replacement licence lists,
 *    or an empty array), preview_entitlements and preview_series (the preview entitlement ids and
 *    series a prerelease licence names, or empty arrays), prerelease_build (true when this build is
 *    a prerelease), build_preview_entitlement, build_preview_series and
 *    build_preview_security_until (yyyy-MM-dd) (the preview entitlement of this prerelease build,
 *    or null in a stable build), updates_until (yyyy-MM-dd), valid_from and valid_until (UTC,
 *    yyyy-MM-ddTHH:mm:ssZ), problem (why the licence is rejected, or a warning about the set-up, or
 *    null when there is neither) and summary (such as "Licensed to Example Corp", followed by the
 *    problem if there is one). A warning does not make the licence invalid, so a valid licence can
 *    have a problem: check valid, not problem, to see whether the locked features work. Free it
 *    with awz_free.
 * @param out_length Receives the length in bytes, without the NUL; may be NULL.
 * @return AWZ_OK, also without a licence; AWZ_ERROR_INVALID_ARGUMENT when out_json is NULL.
 */
AWZ_API awz_status AWZ_CALL awz_license_status(char** out_json, size_t* out_length);

/**
 * States the app id of this application, for an OEM licence, and returns the licence in use.
 *
 * As AwaziraLicense.RegisterAppId in .NET. An OEM licence works only in a process that states the
 * app id it names, whatever the source of the licence. A licence without an app id ignores it. Call
 * it once at startup, before or after awz_license_register. One process serves one app id: calling
 * it again with the same app id does nothing. Stating the app id also makes the library read the
 * replacement licence files of that app id.
 *
 * @param app_id The app id of this application, NUL-terminated UTF-8, exactly as the licence names
 *    it. The comparison is case-sensitive.
 * @param out_json Receives the licence in use, checked against the app id, as JSON with the keys of
 *    awz_license_status; may be NULL. Free it with awz_free.
 * @param out_length Receives the length in bytes, without the NUL; may be NULL.
 * @return AWZ_OK, also when the licence in use does not fit the app id: the JSON then says why;
 *    AWZ_ERROR_INVALID_ARGUMENT when app_id is NULL, empty or only white space, or the process
 *    already uses another app id.
 */
AWZ_API awz_status AWZ_CALL awz_license_register_app_id(const char* app_id, char** out_json, size_t* out_length);

/**
 * Imports a replacement licence file for the app id of this application, and returns the imported
 * licence.
 *
 * As AwaziraLicense.ImportReplacement in .NET. Use it when the licence file of your product is
 * embedded and must change without a new build. The file is stored only when it is valid for this
 * release, names the same app id and takes the place of the licence in use. From then on, every
 * start of the application finds it by itself, once the app id is stated.
 *
 * @param app_id The app id of this application, NUL-terminated UTF-8, exactly as the licence names
 *    it. The process uses this app id from now on, as AwaziraLicense.RegisterAppId in .NET.
 * @param licence The replacement licence file: its bytes, or its text, or the same as one Base64
 *    line.
 * @param length The number of bytes.
 * @param out_json Receives the imported licence as JSON, with the keys of awz_license_status. When
 *    problem is not null, the file was rejected and nothing was stored. Free it with awz_free.
 * @param out_length Receives the length in bytes, without the NUL; may be NULL.
 * @return AWZ_OK when the file was checked, also when it was rejected: the JSON then says why;
 *    AWZ_ERROR_INVALID_ARGUMENT when an argument is NULL, app_id is empty or only white space, or
 *    the process already uses another app id; AWZ_ERROR_IO when the file cannot be stored;
 *    AWZ_ERROR_UNSUPPORTED when the platform cannot store a replacement licence file.
 */
AWZ_API awz_status AWZ_CALL awz_license_import_replacement(const char* app_id, const uint8_t* licence, size_t length, char** out_json, size_t* out_length);

/**
 * Writes a national e-invoice, Polish FA(3) or Italian FatturaPA, from the invoice data in the EN
 * 16931 JSON form, and returns the XML and a report.
 *
 * As InvoiceJson.Read, then KsefInvoice.Write or FatturaPAInvoice.Write, in .NET. The same JSON
 * gives the same bytes on every platform; set created_at for an FA(3) file you compare. Neither
 * format has a PDF form, so awz_document_create_einvoice and einvoice="…" in a template do not take
 * them: send the XML itself.
 *
 * @param format The format, UTF-8: "ksef-fa3" (also "fa3") or "fatturapa".
 * @param invoice_json The invoice in the EN 16931 JSON form, UTF-8, as for awz_einvoice_write_json;
 *    an object with an invoice member, as awz_einvoice_read_xml returns it, works too.
 * @param options_json The options as a JSON object, UTF-8; NULL for the defaults. For "ksef-fa3":
 *    validate (true), fail_on_loss (false), created_at (the time the file is made, such as
 *    "2026-11-23T10:00:00+01:00"; now when unset), system_info ("Awazira.PDF"; null to leave it
 *    out) and preceding_ksef_numbers (the KSeF numbers of corrected invoices by invoice number).
 *    For "fatturapa": validate, fail_on_loss, format_code ("FPR12" or "FPA12"), recipient_code,
 *    transmitter_id, progressive_number, tax_regime ("RF01") and stamp_duty (a number).
 * @param out_xml Receives the XML, UTF-8. Free it with awz_free.
 * @param out_xml_length Receives the number of bytes.
 * @param out_report Receives the report as JSON, UTF-8: format, lossless, lost_terms (term, path
 *    and description of each term the file does not carry), valid, violations (rule, severity and
 *    message) and, for "fatturapa", sdi_violations. Free it with awz_free. May be NULL.
 * @param out_report_length Receives the number of bytes of the report, without the NUL; may be
 *    NULL.
 * @return AWZ_OK; AWZ_ERROR_DATA when the JSON is not valid, or a required business term is missing
 *    or a value has the wrong form; AWZ_ERROR_CONFORMANCE when the invoice breaks a rule of the
 *    format, the schema or an SDI check, with the rules in the message, or when terms would be lost
 *    and fail_on_loss is set; AWZ_ERROR_INVALID_ARGUMENT when format, invoice_json or out_xml is
 *    NULL, the format is unknown or an option is not valid; AWZ_ERROR_LICENSE without an
 *    e-invoicing licence.
 */
AWZ_API awz_status AWZ_CALL awz_einvoice_national_write(const char* format, const char* invoice_json, const char* options_json, uint8_t** out_xml, size_t* out_xml_length, char** out_report, size_t* out_report_length);

/**
 * Reads a national e-invoice, Polish FA(3) or Italian FatturaPA (also signed as .xml.p7m), and
 * returns it as JSON with the invoice in the EN 16931 JSON form.
 *
 * As KsefInvoice.Read or FatturaPAInvoice.Read, in .NET. The signature of a signed FatturaPA file
 * is not checked; awz_xml_signatures and awz_p7m_signatures check it. Pass the invoice member to
 * awz_einvoice_write_json to write the invoice as CII or UBL.
 *
 * @param format The format, UTF-8: "ksef-fa3" (also "fa3") or "fatturapa"; NULL or "" to find it
 *    from the root element of the XML.
 * @param data The XML; for FatturaPA also the DER or Base64 bytes of a CAdES signature (.xml.p7m).
 *    The library reads it during the call. NULL with length 0 is empty.
 * @param length The number of bytes.
 * @param out_json Receives the result as JSON, UTF-8. For "ksef-fa3": format, invoice_kind,
 *    created_at, system_info, preceding_ksef_numbers, valid, schema_violations, unread_elements and
 *    invoice. For "fatturapa": format, format_code, transmitter_id, progressive_number,
 *    recipient_code, recipient_pec, tax_regime, stamp_duty, signed, valid, sdi_violations,
 *    unread_elements, invoice and additional_invoices (the other invoices of a batch).
 *    unread_elements names each element the EN 16931 model does not hold (term, path and
 *    description). Free it with awz_free.
 * @param out_length Receives the number of bytes, without the NUL; may be NULL.
 * @return AWZ_OK, also when the file breaks rules (valid is then false); AWZ_ERROR_DATA when the
 *    data is not an invoice of the format; AWZ_ERROR_INVALID_ARGUMENT when out_json is NULL, the
 *    format is unknown, or it is NULL and the XML is in neither format; AWZ_ERROR_LICENSE without
 *    an e-invoicing licence.
 */
AWZ_API awz_status AWZ_CALL awz_einvoice_national_read(const char* format, const uint8_t* data, size_t length, char** out_json, size_t* out_length);

/**
 * Builds or checks a payment or fiscal code: the Swiss QR-bill check, the Portuguese fiscal QR code
 * and the KSeF verification codes.
 *
 * As QrBill.TryParse and QrBill.CheckGuidelines, PortugalFiscalQr.Check, ToPayload and TryParse,
 * and KsefQr.InvoiceUrl and KsefQr.CertificateUrl, in .NET. Encode a payload or URL with a QR code
 * in a template (<barcode type="qr">). The certificate code is signed with RSASSA-PSS or ECDSA,
 * whose signatures differ from call to call; every other operation gives the same JSON every time.
 *
 * @param operation The operation, UTF-8: "qr-bill-check" (the payload of a QR-bill, checked against
 *    version 2.3 or 2.4 of the Swiss implementation guidelines), "portugal-fiscal-qr" (the payload
 *    of a Portuguese fiscal QR code from its fields), "portugal-fiscal-qr-read" (the fields of a
 *    received payload), "ksef-invoice-url" (the invoice code KOD I of an FA(3) invoice) or
 *    "ksef-certificate-url" (the certificate code KOD II, signed with the key of a KSeF offline
 *    certificate in a PKCS#12 file; for a key that the library cannot read, use
 *    awz_ksef_signing_input and awz_ksef_certificate_url).
 * @param request_json The request as a JSON object, UTF-8. The page "Payment and fiscal codes"
 *    (einvoice/payment-codes) of the documentation names the members of each operation.
 * @param data The bytes of the invoice XML for "ksef-invoice-url" and "ksef-certificate-url",
 *    exactly as sent to KSeF; NULL with data_length 0 for the other operations.
 * @param data_length The number of bytes.
 * @param out_json Receives the result as JSON, UTF-8: for "qr-bill-check" guidelines, valid and
 *    problems (line, field and message); for "portugal-fiscal-qr" valid, problems and payload (null
 *    when invalid); for "portugal-fiscal-qr-read" valid, problems and code (the fields, null when
 *    invalid); for the KSeF operations url and hash. Free it with awz_free.
 * @param out_length Receives the number of bytes, without the NUL; may be NULL.
 * @return AWZ_OK, also when a code breaks rules (valid is then false); AWZ_ERROR_DATA when the
 *    request is not valid JSON; AWZ_ERROR_INVALID_ARGUMENT when operation, request_json or out_json
 *    is NULL, the operation is unknown, a member is missing or unknown or has a wrong value, or the
 *    PKCS#12 file cannot be read.
 */
AWZ_API awz_status AWZ_CALL awz_payment_code(const char* operation, const char* request_json, const uint8_t* data, size_t data_length, char** out_json, size_t* out_length);

/**
 * Gets the bytes that a signer of the caller signs for the KSeF certificate code (KOD II): the
 * first of two steps.
 *
 * For a key that the library cannot read, such as a key in a hardware security module or a key
 * store. Sign the bytes with RSASSA-PSS and SHA-256 (salt length 32) for an RSA key, or with ECDSA
 * P-256 and SHA-256 in the IEEE P1363 format (r and s, 64 bytes) for an EC key. Then pass the
 * signature to awz_ksef_certificate_url with the same request and XML. As the signer of
 * KsefQr.CertificateUrl in .NET, which gets the same bytes.
 *
 * @param request_json The request as a JSON object, UTF-8: the members of "ksef-certificate-url" of
 *    awz_payment_code, with certificate_serial (the serial number of the KSeF offline certificate,
 *    hexadecimal) instead of pkcs12 and password: seller_nip, context_type, context_id,
 *    certificate_serial and environment.
 * @param data The bytes of the invoice XML, exactly as sent to KSeF. NULL with data_length 0 is
 *    empty.
 * @param data_length The number of bytes.
 * @param out_input Receives the bytes to sign: the UTF-8 bytes of the URL without "https://" and
 *    without the signature. Free them with awz_free.
 * @param out_input_length Receives the number of bytes.
 * @return AWZ_OK; AWZ_ERROR_DATA when the request is not valid JSON; AWZ_ERROR_INVALID_ARGUMENT
 *    when request_json, out_input or out_input_length is NULL, or a member is missing or unknown or
 *    has a wrong value, such as a pkcs12 member.
 */
AWZ_API awz_status AWZ_CALL awz_ksef_signing_input(const char* request_json, const uint8_t* data, size_t data_length, uint8_t** out_input, size_t* out_input_length);

/**
 * Builds the KSeF certificate code (KOD II) with the signature of a signer of the caller: the
 * second of two steps.
 *
 * The library does not check the signature; KSeF does. The URL ends with the signature in
 * Base64url, so the same signature gives the same URL as in .NET and in the browser. Pass the same
 * request and the same XML as to awz_ksef_signing_input. This function builds the URL again from
 * its own request and XML and does not compare them with the first step. Another request or XML
 * gives a URL with a signature over other bytes: an invalid code, without an error.
 *
 * @param request_json The request as a JSON object, UTF-8, as for awz_ksef_signing_input.
 * @param data The bytes of the invoice XML, as for awz_ksef_signing_input.
 * @param data_length The number of bytes.
 * @param signature The signature over the bytes of awz_ksef_signing_input: RSASSA-PSS with SHA-256,
 *    or ECDSA P-256 with SHA-256 in the IEEE P1363 format.
 * @param signature_length The number of bytes of the signature.
 * @param out_json Receives the result as JSON, UTF-8, as "ksef-certificate-url" of awz_payment_code
 *    gives it: url and hash. Free it with awz_free.
 * @param out_length Receives the number of bytes, without the NUL; may be NULL.
 * @return AWZ_OK; AWZ_ERROR_DATA when the request is not valid JSON; AWZ_ERROR_INVALID_ARGUMENT
 *    when request_json or out_json is NULL, a member is missing or unknown or has a wrong value, or
 *    the signature is empty.
 */
AWZ_API awz_status AWZ_CALL awz_ksef_certificate_url(const char* request_json, const uint8_t* data, size_t data_length, const uint8_t* signature, size_t signature_length, char** out_json, size_t* out_length);

/**
 * Creates the envelope of a business document and returns it as JSON.
 *
 * As PeppolSbdh.Create, then PeppolEnvelopeJson.ToJson, in .NET. The sender, the receiver, the
 * document type and the process come from the document. The instance identifier is a new UUID and
 * the creation time is now, in UTC; change them, or any other member, in the JSON before
 * awz_einvoice_envelope_write.
 *
 * @param payload The UTF-8 XML of a UBL Invoice, CreditNote or ApplicationResponse, or of a CII
 *    CrossIndustryInvoice. NULL with length 0 is empty XML.
 * @param length The number of bytes.
 * @param country_c1 The ISO 3166-1 alpha-2 code of the country of the original sender, UTF-8, such
 *    as "BE".
 * @param out_json Receives the envelope as JSON, UTF-8, in the form of the schema
 *    peppol-envelope-1.schema.json. Free it with awz_free.
 * @param out_length Receives the number of bytes, without the NUL; may be NULL.
 * @return AWZ_OK; AWZ_ERROR_DATA when the payload is not well-formed XML;
 *    AWZ_ERROR_INVALID_ARGUMENT when country_c1 or out_json is NULL, or the payload is no document
 *    the envelope knows or misses a party, the customization or the process; AWZ_ERROR_LICENSE
 *    without an e-invoicing licence.
 */
AWZ_API awz_status AWZ_CALL awz_einvoice_envelope_create(const uint8_t* payload, size_t length, const char* country_c1, char** out_json, size_t* out_length);

/**
 * Writes an envelope with its business document or a binary or text payload: the whole Peppol
 * message.
 *
 * As PeppolEnvelopeJson.Read, then PeppolSbdh.Write, in .NET. The same JSON and payload give the
 * same bytes on every platform and in every binding. The business document is copied as it is, with
 * its prefixes and line breaks.
 *
 * @param envelope_json The envelope as JSON, UTF-8, in the form of peppol-envelope-1.schema.json;
 *    an object with an envelope member, as awz_einvoice_envelope_read returns it, works too.
 * @param payload The UTF-8 XML of the business document; with content_json, the bytes of the binary
 *    or text payload. NULL with length 0 is empty.
 * @param length The number of bytes.
 * @param content_json NULL for an XML business document; for a payload that is not XML, its
 *    description as JSON, UTF-8: kind ("binary" or "text"), mimeType and, for binary data,
 *    encoding.
 * @param out_xml Receives the message, UTF-8. Free it with awz_free.
 * @param out_length Receives the number of bytes.
 * @return AWZ_OK; AWZ_ERROR_DATA when the JSON is not valid or a member is missing or has the wrong
 *    type or value, or when the payload is not well-formed XML; AWZ_ERROR_INVALID_ARGUMENT when
 *    envelope_json or out_xml is NULL, or when the envelope breaks a fatal rule (such as
 *    BR-SBDH-1), with each rule in the message; AWZ_ERROR_LICENSE without an e-invoicing licence.
 */
AWZ_API awz_status AWZ_CALL awz_einvoice_envelope_write(const char* envelope_json, const uint8_t* payload, size_t length, const char* content_json, uint8_t** out_xml, size_t* out_length);

/**
 * Reads a Peppol message: the envelope, the business document in it and the broken envelope rules.
 *
 * As PeppolSbdh.Read, then PeppolEnvelopeJson.ToJson, in .NET. The reader refuses DTDs and keeps to
 * the default limits of EInvoiceReadOptions. Pass payload to awz_einvoice_read_xml or
 * awz_einvoice_status_read; envelope goes back into awz_einvoice_envelope_write as it is.
 *
 * @param xml The UTF-8 XML of the message. The library reads it during the call. NULL with length 0
 *    is empty XML.
 * @param length The number of bytes.
 * @param language The language of the rule texts, UTF-8: "en", "de" or "fr", also with a region
 *    such as "fr-BE"; NULL or "" for English.
 * @param out_json Receives the result as JSON, UTF-8: result ("envelope-read"), version, language,
 *    valid, envelope, either payload (an XML business document as XML text) or content (a binary or
 *    text payload: kind, mimeType, encoding and data in Base64, without payload, so the data is
 *    there once), errors, warnings and violations, each with rule, severity, text and message. Free
 *    it with awz_free.
 * @param out_length Receives the number of bytes, without the NUL; may be NULL.
 * @return AWZ_OK, also when the envelope breaks rules (valid is then false); AWZ_ERROR_DATA when
 *    the XML is no envelope the library can read; AWZ_ERROR_INVALID_ARGUMENT when out_json is NULL
 *    or the language is not en, de or fr; AWZ_ERROR_LICENSE without an e-invoicing licence.
 */
AWZ_API awz_status AWZ_CALL awz_einvoice_envelope_read(const uint8_t* xml, size_t length, const char* language, char** out_json, size_t* out_length);

/**
 * Checks an envelope against its business document or payload and returns the broken rules.
 *
 * As PeppolEnvelopeJson.Read, then PeppolSbdh.Check and PeppolEnvelopeJson.CheckToJson, in .NET:
 * BR-SBDH-1 to 4, the participant identifiers and the AWAZIRA-SBDH rules.
 * awz_einvoice_envelope_write refuses an envelope this call reports as not valid.
 *
 * @param envelope_json The envelope as JSON, UTF-8, as for awz_einvoice_envelope_write.
 * @param payload The UTF-8 XML of the business document; with content_json, the bytes of the
 *    payload. NULL with length 0 is empty.
 * @param length The number of bytes.
 * @param content_json NULL for an XML business document; otherwise the description of the payload,
 *    as for awz_einvoice_envelope_write.
 * @param language The language of the rule texts, UTF-8: "en", "de" or "fr"; NULL or "" for
 *    English.
 * @param out_json Receives the result as JSON, UTF-8: result ("envelope-check"), version, language,
 *    valid, errors, warnings and violations, each with rule, severity, text and message. Free it
 *    with awz_free.
 * @param out_length Receives the number of bytes, without the NUL; may be NULL.
 * @return AWZ_OK, also when the envelope breaks rules (valid is then false); AWZ_ERROR_DATA when
 *    the JSON is not valid or the payload is not well-formed XML; AWZ_ERROR_INVALID_ARGUMENT when
 *    envelope_json or out_json is NULL or the language is not en, de or fr; AWZ_ERROR_LICENSE
 *    without an e-invoicing licence.
 */
AWZ_API awz_status AWZ_CALL awz_einvoice_envelope_check(const char* envelope_json, const uint8_t* payload, size_t length, const char* content_json, const char* language, char** out_json, size_t* out_length);

/**
 * Reads a Peppol message, as awz_einvoice_envelope_read does, and checks BR-SBDH-1 to 4 with the
 * rule packs you choose.
 *
 * As PeppolSbdh.Read with EInvoiceValidationOptions, then PeppolEnvelopeJson.ToJson, in .NET. Pass
 * the same rule packs, pins and date to awz_einvoice_validate_xml_rule_packs for the payload, so
 * the envelope and the invoice are checked with one Peppol release.
 *
 * @param xml The UTF-8 XML of the message. The library reads it during the call. NULL with length 0
 *    is empty XML.
 * @param length The number of bytes.
 * @param language The language of the rule texts, UTF-8: "en", "de" or "fr", also with a region
 *    such as "fr-BE"; NULL or "" for English.
 * @param rule_packs_json Further rule packs as JSON in the format of awz_einvoice_rule_packs,
 *    UTF-8; NULL for the shipped packs only.
 * @param pins Pinned packs, UTF-8: family=pack items, comma-separated, such as "peppol=3.1.0"; NULL
 *    or "" for none. Only the peppol pin applies to the envelope.
 * @param date The date the packs are selected for, UTF-8, in the form yyyy-MM-dd; NULL or "" for
 *    the issue date of the invoice.
 * @param out_json Receives the result as JSON, UTF-8, as for awz_einvoice_envelope_read. Free it
 *    with awz_free.
 * @param out_length Receives the number of bytes, without the NUL; may be NULL.
 * @return AWZ_OK, also when the envelope breaks rules (valid is then false); AWZ_ERROR_DATA when
 *    the XML is no envelope the library can read; AWZ_ERROR_INVALID_ARGUMENT when out_json is NULL,
 *    the language is not en, de or fr, rule_packs_json is not valid, a pin names no pack of its
 *    family, or the date is not valid; AWZ_ERROR_LICENSE without an e-invoicing licence.
 */
AWZ_API awz_status AWZ_CALL awz_einvoice_envelope_read_rule_packs(const uint8_t* xml, size_t length, const char* language, const char* rule_packs_json, const char* pins, const char* date, char** out_json, size_t* out_length);

/**
 * Checks an envelope against its business document or payload, as awz_einvoice_envelope_check does,
 * with the rule packs you choose for BR-SBDH-1 to 4.
 *
 * As PeppolEnvelopeJson.Read, then PeppolSbdh.Check with EInvoiceValidationOptions and
 * PeppolEnvelopeJson.CheckToJson, in .NET. A binary or text payload has no BR-SBDH rules, so the
 * rule packs do not change its check.
 *
 * @param envelope_json The envelope as JSON, UTF-8, as for awz_einvoice_envelope_write.
 * @param payload The UTF-8 XML of the business document; with content_json, the bytes of the
 *    payload. NULL with length 0 is empty.
 * @param length The number of bytes.
 * @param content_json NULL for an XML business document; otherwise the description of the payload,
 *    as for awz_einvoice_envelope_write.
 * @param language The language of the rule texts, UTF-8: "en", "de" or "fr"; NULL or "" for
 *    English.
 * @param rule_packs_json Further rule packs as JSON in the format of awz_einvoice_rule_packs,
 *    UTF-8; NULL for the shipped packs only.
 * @param pins Pinned packs, UTF-8: family=pack items, comma-separated, such as "peppol=3.1.0"; NULL
 *    or "" for none. Only the peppol pin applies to the envelope.
 * @param date The date the packs are selected for, UTF-8, in the form yyyy-MM-dd; NULL or "" for
 *    the issue date of the invoice.
 * @param out_json Receives the result as JSON, UTF-8, as for awz_einvoice_envelope_check. Free it
 *    with awz_free.
 * @param out_length Receives the number of bytes, without the NUL; may be NULL.
 * @return AWZ_OK, also when the envelope breaks rules (valid is then false); AWZ_ERROR_DATA when
 *    the JSON is not valid or the payload is not well-formed XML; AWZ_ERROR_INVALID_ARGUMENT when
 *    envelope_json or out_json is NULL, the language is not en, de or fr, rule_packs_json is not
 *    valid, a pin names no pack of its family, or the date is not valid; AWZ_ERROR_LICENSE without
 *    an e-invoicing licence.
 */
AWZ_API awz_status AWZ_CALL awz_einvoice_envelope_check_rule_packs(const char* envelope_json, const uint8_t* payload, size_t length, const char* content_json, const char* language, const char* rule_packs_json, const char* pins, const char* date, char** out_json, size_t* out_length);

/**
 * Normalises and checks a Peppol participant identifier.
 *
 * As PeppolParticipantId.Parse, Normalize and Check, then PeppolEnvelopeJson.ParticipantToJson, in
 * .NET. Normalising and checking an identifier is free: the call needs no licence.
 *
 * @param id The identifier, UTF-8, such as "0208:0477.472.701" or
 *    "iso6523-actorid-upis::9925:be0477472701".
 * @param language The language of the rule texts, UTF-8: "en", "de" or "fr"; NULL or "" for
 *    English.
 * @param out_json Receives the result as JSON, UTF-8: result ("participant-check"), version,
 *    language, valid, id (normalised), scheme, value, uri, errors, warnings and violations, each
 *    with rule, severity, text and message. Free it with awz_free.
 * @param out_length Receives the number of bytes, without the NUL; may be NULL.
 * @return AWZ_OK, also when the identifier breaks rules (valid is then false);
 *    AWZ_ERROR_INVALID_ARGUMENT when id or out_json is NULL, the text is no scheme:value pair, or
 *    the language is not en, de or fr.
 */
AWZ_API awz_status AWZ_CALL awz_einvoice_participant_check(const char* id, const char* language, char** out_json, size_t* out_length);

/**
 * Parses a template and renders it with JSON data in one call, with the folder, the URLs and the
 * data URI limit it reads files from.
 *
 * @param axt The template source, NUL-terminated UTF-8.
 * @param json The data as a JSON document; NULL renders without data.
 * @param culture The culture, such as de-DE; NULL for the template's lang.
 * @param options Where the template reads files; NULL for the defaults of awz_render.
 * @param out_pdf Receives the PDF bytes. Free them with awz_free.
 * @param out_length Receives the number of bytes.
 * @return AWZ_OK, or the errors of awz_template_parse_with_options and awz_template_render.
 */
AWZ_API awz_status AWZ_CALL awz_render_with_options(const char* axt, const char* json, const char* culture, const awz_template_options* options, uint8_t** out_pdf, size_t* out_length);

/**
 * Parses and checks an AXT template.
 *
 * Includes, images and style sheets are read from files under the working directory of the process;
 * absolute paths, paths outside that folder and URLs are refused. Data URIs always work. To change
 * that, use awz_template_parse_with_options. Parse a template once and render it many times; that
 * saves the parsing and checking.
 *
 * @param axt The template source, NUL-terminated UTF-8.
 * @param out_template Receives the template handle; NULL on failure. Free it with
 *    awz_template_free.
 * @return AWZ_OK; AWZ_ERROR_TEMPLATE when the template has errors (the message lists each with line
 *    and column).
 */
AWZ_API awz_status AWZ_CALL awz_template_parse(const char* axt, awz_template** out_template);

/**
 * Parses and checks an AXT template, with the folder, the URLs and the data URI limit it reads its
 * includes, images and style sheets from.
 *
 * The template keeps the options: awz_template_render and awz_template_render_document read images
 * and translate the same way. A relative base_path, and a NULL one, starts from the working
 * directory at the time of this call. The library copies the files in memory and the translations,
 * so the caller may free them after this call.
 *
 * @param axt The template source, NUL-terminated UTF-8.
 * @param options Where the template reads files, its files in memory and its translations; NULL for
 *    the defaults of awz_template_parse.
 * @param out_template Receives the template handle; NULL on failure. Free it with
 *    awz_template_free.
 * @return AWZ_OK; AWZ_ERROR_TEMPLATE when the template has errors, such as an include it cannot
 *    read; AWZ_ERROR_INVALID_ARGUMENT for options that do not go together, such as allow_http
 *    without allow_urls, an allowed base URL that is not an absolute http:// or https:// URL, a
 *    base path that is not a folder, or a file in memory without a reference or with a reference
 *    given twice; AWZ_ERROR_DATA when the translations are not valid JSON or not an object of
 *    cultures that hold objects of namespaces.
 */
AWZ_API awz_status AWZ_CALL awz_template_parse_with_options(const char* axt, const awz_template_options* options, awz_template** out_template);

/**
 * Parses and checks an AXT template, with the fonts and the printing condition that its
 * conformance="…" standards need.
 *
 * The render of a template with conformance="…" converts and checks the file. It fails with
 * AWZ_ERROR_CONFORMANCE when the file does not meet a standard, such as PDF/X-4 without a printer
 * profile.
 *
 * @param axt The template source, NUL-terminated UTF-8.
 * @param options The fonts and the printing condition, or NULL for none (then the same as
 *    awz_template_parse). fallback_font and fonts embed the fonts the pages do not embed, such as
 *    the standard Helvetica: PDF/A, PDF/UA and PDF/X embed every font. output_profile,
 *    output_condition_identifier and output_condition give the printing condition of PDF/X-4: the
 *    output device (prtr) profile of the press. With a PDF/A level, both output intents share it.
 *    ignore_font_embedding_restrictions embeds fonts whose licence restricts embedding. The
 *    template names its standards, so pdfa, pdfua, pdfx, language, title,
 *    remove_forbidden_attachments, report_only, modification_date and xmp_properties must be unset.
 *    The library copies the fonts and the profile.
 * @param out_template Receives the template handle; NULL on failure. Free it with
 *    awz_template_free.
 * @return AWZ_OK; AWZ_ERROR_TEMPLATE when the template has errors (the message lists each with line
 *    and column); AWZ_ERROR_INVALID_ARGUMENT when the options set a standard or a field the
 *    template does not use, or a length without its data; AWZ_ERROR_DATA when a font cannot be
 *    read.
 */
AWZ_API awz_status AWZ_CALL awz_template_parse_with_conformance(const char* axt, const awz_conformance_options* options, awz_template** out_template);

/**
 * Frees a template.
 *
 * Freeing a handle twice, or a handle of another kind, is reported through awz_last_error_message
 * and otherwise ignored. A valid or NULL handle leaves the last error as it is.
 *
 * @param tmpl The template, or NULL (then nothing happens).
 */
AWZ_API void AWZ_CALL awz_template_free(awz_template* tmpl);

/**
 * Renders a template with JSON data into PDF bytes.
 *
 * The same template, data and culture always give the same bytes.
 *
 * @param tmpl The template.
 * @param json The data as a JSON document, NUL-terminated UTF-8; NULL renders without data.
 * @param culture The culture for numbers, dates and translations, such as de-DE; NULL for the
 *    template's lang, then the invariant culture.
 * @param out_pdf Receives the PDF bytes. Free them with awz_free.
 * @param out_length Receives the number of bytes.
 * @return AWZ_OK; AWZ_ERROR_DATA for invalid JSON; AWZ_ERROR_TEMPLATE when rendering fails on the
 *    data (such as a value an expression cannot format or convert); AWZ_ERROR_LAYOUT when content
 *    does not fit; AWZ_ERROR_INVALID_ARGUMENT for an unknown culture.
 */
AWZ_API awz_status AWZ_CALL awz_template_render(awz_template* tmpl, const char* json, const char* culture, uint8_t** out_pdf, size_t* out_length);

/**
 * Renders a template with JSON data into an open document, to change it further before saving, for
 * example to add and fill form fields.
 *
 * @param tmpl The template.
 * @param json The data as a JSON document; NULL renders without data.
 * @param culture The culture, such as de-DE; NULL for the template's lang.
 * @param out_document Receives the document handle. Free it with awz_document_free.
 * @return AWZ_OK, or the errors of awz_template_render.
 */
AWZ_API awz_status AWZ_CALL awz_template_render_document(awz_template* tmpl, const char* json, const char* culture, awz_document** out_document);

/**
 * Parses a template and renders it with JSON data in one call.
 *
 * For many documents from one template, parse it once with awz_template_parse instead.
 *
 * @param axt The template source, NUL-terminated UTF-8.
 * @param json The data as a JSON document; NULL renders without data.
 * @param culture The culture, such as de-DE; NULL for the template's lang.
 * @param out_pdf Receives the PDF bytes. Free them with awz_free.
 * @param out_length Receives the number of bytes.
 * @return AWZ_OK, or the errors of awz_template_parse and awz_template_render.
 */
AWZ_API awz_status AWZ_CALL awz_render(const char* axt, const char* json, const char* culture, uint8_t** out_pdf, size_t* out_length);

/**
 * Returns the PDF/A level, the PDF/UA part and the PDF/X part that the document claims in its
 * metadata, and its PDF/VT part when it claims one.
 *
 * As PdfA.Detect, PdfUa.Detect, PdfX.Detect and PdfVt.Detect in .NET. A claim is not a check: use
 * awz_document_validate.
 *
 * @param document The document.
 * @param out_json Receives a JSON object, {"pdfa":"PDF/A-3b","pdfua":null,"pdfx":null},
 *    NUL-terminated UTF-8; null for a standard it does not claim. A document that claims PDF/VT
 *    adds a pdfvt member: {"pdfa":null,"pdfua":null,"pdfx":"PDF/X-4","pdfvt":"PDF/VT-1"}. Free it
 *    with awz_free.
 * @param out_length Receives the length in bytes, without the NUL; may be NULL.
 * @return AWZ_OK; AWZ_ERROR_ENCRYPTION for an encrypted file opened without its key, whose metadata
 *    cannot be read.
 */
AWZ_API awz_status AWZ_CALL awz_document_conformance(awz_document* document, char** out_json, size_t* out_length);

/**
 * Checks the document against PDF/A, PDF/UA, PDF/X or PDF/VT and returns the report.
 *
 * As PdfValidator.Validate in .NET. Each failure has standard, clause, rule, message, severity
 * ("requirement"; this call does not report recommendations, see
 * awz_document_validate_with_options), page (from 0, or null when the problem is not on one page)
 * and object (the indirect object, such as "12 0 R", or null when the problem is not in one). The
 * report lists at most 100 failures of one rule; truncated says when it left some out. A file that
 * claims no standard never passes a check of its claims: name the standards to check such a file.
 * The rules on the file structure read the bytes the document was opened from. After edits through
 * this interface, such as awz_document_stamp or awz_document_set_info, the report can mix those
 * bytes with the edited objects. To check edits, save the document and open the saved bytes.
 *
 * @param document The document; it is not changed.
 * @param standards The standards, separated by commas, such as PDF/A-3b,PDF/UA-1, PDF/X-4 or
 *    PDF/VT-1; NULL or empty for the standards the document claims. PDF/VT-1 includes the PDF/X-4
 *    rules.
 * @param out_json Receives the report as JSON, NUL-terminated UTF-8:
 *    {"valid":true,"standards":[...],"failures":[...],"truncated":false}. Free it with awz_free.
 * @param out_length Receives the length in bytes, without the NUL; may be NULL.
 * @return AWZ_OK, also when the document fails; AWZ_ERROR_INVALID_ARGUMENT when a name is not a
 *    standard, or when standards is NULL or empty and the document claims no standard;
 *    AWZ_ERROR_ENCRYPTION for an encrypted file opened without its key.
 */
AWZ_API awz_status AWZ_CALL awz_document_validate(awz_document* document, const char* standards, char** out_json, size_t* out_length);

/**
 * Checks the document against PDF/A, PDF/UA, PDF/X or PDF/VT with options, such as the
 * recommendations of the standards, and returns the report.
 *
 * As PdfValidator.Validate with ValidationProfile.IncludeRecommendations in .NET. With
 * recommendations set, the report lists the recommendations of the standards too, each with the
 * severity "recommendation". They never make the document fail: valid counts the requirements only.
 *
 * @param document The document; it is not changed.
 * @param standards The standards, as for awz_document_validate; NULL or empty for the standards the
 *    document claims.
 * @param options How to check; NULL checks as awz_document_validate does.
 * @param out_json Receives the report as JSON, as for awz_document_validate. Free it with awz_free.
 * @param out_length Receives the length in bytes, without the NUL; may be NULL.
 * @return The results of awz_document_validate; AWZ_ERROR_INVALID_ARGUMENT also when the size field
 *    of options is not valid.
 */
AWZ_API awz_status AWZ_CALL awz_document_validate_with_options(awz_document* document, const char* standards, const awz_validate_options* options, char** out_json, size_t* out_length);

/**
 * Converts the document to PDF/A, PDF/UA, PDF/X or a combination, and returns the new file.
 *
 * As PdfUa.Convert, then PdfA.Convert, then PdfX.Convert, in .NET. The conversion fixes what it
 * can: it embeds fonts (with fallback_font for the fonts the file does not embed), adds the output
 * intent (for PDF/X with output_profile, the printer profile) and the XMP metadata, and removes
 * what the standard forbids. It cannot add tags to untagged content. The conversion and its report
 * are free: the report checks the file this call made. To open the result, pass the bytes to
 * awz_document_open.
 *
 * @param document The document; it is not changed.
 * @param options The standards, with pdfa, pdfua or pdfx set, or more than one. The library copies
 *    the font and the profile.
 * @param out_pdf Receives the converted file. Free it with awz_free.
 * @param out_length Receives the number of bytes.
 * @param out_report Receives what changed and the check, as JSON:
 *    {"conformant":true,"changes":[...],"report":{...}}, with the report of awz_document_validate.
 *    Free it with awz_free. May be NULL.
 * @param out_report_length Receives the length of the report in bytes, without the NUL; may be
 *    NULL.
 * @return AWZ_OK; AWZ_ERROR_CONFORMANCE when the file still fails and report_only is not set;
 *    AWZ_ERROR_INVALID_ARGUMENT as for awz_builder_set_conformance; AWZ_ERROR_DATA when the
 *    fallback font cannot be read; AWZ_ERROR_ENCRYPTION for an encrypted file opened without its
 *    key.
 */
AWZ_API awz_status AWZ_CALL awz_document_convert(awz_document* document, const awz_conformance_options* options, uint8_t** out_pdf, size_t* out_length, char** out_report, size_t* out_report_length);

/**
 * Reads the e-invoice (ZUGFeRD, Factur-X or XRechnung) attached to the document, and checks it.
 *
 * As PdfDocument.ReadEInvoice in .NET. It looks for factur-x.xml, xrechnung.xml and
 * zugferd-invoice.xml first, then for any attached XML file that is an invoice. valid and
 * violations come from the invoice rules of the profile (EN 16931 when the profile is unknown).
 * visual_totals_match says whether the page text shows the amount due; null when the text cannot be
 * read. visible_check compares the visible pages with the XML, as
 * EInvoiceVisibleCheck.CheckReceived in .NET: only the text a person sees counts. It has has_text,
 * consistent, and fields with field, business_term, status (match, mismatch, missing, not_in_xml,
 * or hidden when the value is only in text a person does not see), visible_value and xml_value for
 * each mandatory field, and warnings: one line per page where hidden text was not fully judged (too
 * many shapes), where text in the colour of its background or covered by a later shape counts as
 * visible. It reads the page text, so the call takes longer when out_json is set. is_viewing_copy
 * is true for a viewing copy: the invoice XML is attached with the relationship Source, no
 * attachment is Alternative or Data, and the XMP metadata names no hybrid e-invoice. warnings lists
 * what the reader noticed about the PDF, such as a viewing copy, as EmbeddedEInvoice.Warnings; it
 * is empty otherwise.
 *
 * @param document The document.
 * @param out_xml Receives the bytes of the invoice XML, or NULL when the document has no e-invoice.
 *    Free them with awz_free.
 * @param out_xml_length Receives the number of bytes; 0 when there is no e-invoice.
 * @param out_json Receives the facts as JSON, or NULL when there is no e-invoice: file_name,
 *    relationship, is_viewing_copy, profile, standard, syntax, guideline_id, number,
 *    visual_totals_match, valid, violations, visible_check and warnings. Free it with awz_free. May
 *    be NULL.
 * @param out_json_length Receives the length in bytes, without the NUL; may be NULL.
 * @return AWZ_OK, also when there is no e-invoice; AWZ_ERROR_DATA when an attachment with an
 *    e-invoice file name is not a readable invoice; AWZ_ERROR_PDF when it cannot be decoded or is
 *    too large; AWZ_ERROR_ENCRYPTION for an encrypted file opened without its key.
 */
AWZ_API awz_status AWZ_CALL awz_document_einvoice(awz_document* document, uint8_t** out_xml, size_t* out_xml_length, char** out_json, size_t* out_json_length);

/**
 * Makes a ZUGFeRD or Factur-X e-invoice from the document and an invoice XML, and returns the new
 * file.
 *
 * As EInvoicePdf.Create in .NET, with the invoice from EInvoiceXml.Read. The library always writes
 * the XML again as CII with the profile, also for AWZ_EINVOICE_XRECHNUNG and for UBL input. It
 * attaches the XML as factur-x.xml (xrechnung.xml for AWZ_EINVOICE_XRECHNUNG) with the relationship
 * of the profile, writes the Factur-X XMP metadata and converts the file to PDF/A-3. The amounts of
 * the XML must match what the PDF shows. A UBL XRechnung cannot be embedded as UBL.
 *
 * @param document The visible invoice; it is not changed.
 * @param xml The invoice XML, in CII or UBL. The library reads it during the call. NULL with
 *    xml_length 0 is empty XML.
 * @param xml_length The number of bytes.
 * @param profile The profile to write; AWZ_EINVOICE_AUTO for the profile the XML names.
 * @param options The PDF/A level, a part 3 level (PDF/A-3b when unset), the fallback font,
 *    remove_forbidden_attachments and report_only; NULL for the defaults. pdfua, language and title
 *    must be unset.
 * @param out_pdf Receives the e-invoice PDF. Free it with awz_free.
 * @param out_length Receives the number of bytes.
 * @param out_report Receives the checks as JSON: profile, valid and violations (the invoice rules),
 *    conformant, changes and report (PDF/A), as for awz_document_convert, and visible_check (the
 *    visible pages against the XML, as for awz_document_einvoice; null when the check does not
 *    run). Free it with awz_free. May be NULL.
 * @param out_report_length Receives the length of the report in bytes, without the NUL; may be
 *    NULL.
 * @return AWZ_OK; AWZ_ERROR_DATA when the XML is not an invoice the library can read;
 *    AWZ_ERROR_CONFORMANCE when the invoice breaks a rule of its profile, or the file does not meet
 *    PDF/A, and report_only is not set; AWZ_ERROR_INVALID_ARGUMENT when the level is not part 3,
 *    the XML names no profile and profile is AWZ_EINVOICE_AUTO, the profile is AWZ_EINVOICE_PEPPOL
 *    (or the XML names Peppol), which has no PDF form, or the document already has an attachment
 *    with the e-invoice file name; AWZ_ERROR_ENCRYPTION for an encrypted file opened without its
 *    key.
 */
AWZ_API awz_status AWZ_CALL awz_document_create_einvoice(awz_document* document, const uint8_t* xml, size_t xml_length, awz_einvoice_profile profile, const awz_conformance_options* options, uint8_t** out_pdf, size_t* out_length, char** out_report, size_t* out_report_length);

/**
 * Makes a hybrid e-invoice PDF in a profile named by its registry identifier, such as
 * "extended-ctc-fr", from the document and an invoice XML, and returns the new file.
 *
 * As EInvoicePdf.Create with an EInvoiceProfileDefinition in .NET, with the invoice from
 * EInvoiceXml.Read. The library writes the XML again as CII with the profile and attaches it with
 * the file name and relationship of the profile ("pdf" in the registry JSON). The XMP metadata
 * names that file and the conformance level of the base profile. A profile on a Factur-X level
 * writes the specification identifier (BT-24) of that level, as Factur-X requires. For the shipped
 * profiles "minimum" to "xrechnung", the result is the same as awz_document_create_einvoice with
 * the matching awz_einvoice_profile value.
 *
 * @param document The visible invoice; it is not changed.
 * @param xml The invoice XML, in CII, UBL or ebInterface 4.3 to 6.1. The library reads it during
 *    the call. NULL with xml_length 0 is empty XML.
 * @param xml_length The number of bytes.
 * @param profile The identifier of the profile to embed, UTF-8, such as "en16931", "xrechnung" or
 *    "extended-ctc-fr" (awz_einvoice_profiles lists them); NULL or "" for the profile the XML
 *    names. The profile must have a PDF form with CII.
 * @param profiles_json Further profiles as JSON in the format of awz_einvoice_profiles, UTF-8; they
 *    add to or replace the shipped ones for this call. NULL for the shipped profiles only.
 * @param options The PDF/A level, a part 3 level (PDF/A-3b when unset), the fallback font,
 *    remove_forbidden_attachments and report_only; NULL for the defaults. pdfua, language and title
 *    must be unset.
 * @param out_pdf Receives the e-invoice PDF. Free it with awz_free.
 * @param out_length Receives the number of bytes.
 * @param out_report Receives the checks as JSON: profile and profile_id, valid and violations (the
 *    invoice rules), and conformant, changes and report (PDF/A), as for
 *    awz_document_create_einvoice. Free it with awz_free. May be NULL.
 * @param out_report_length Receives the length of the report in bytes, without the NUL; may be
 *    NULL.
 * @return AWZ_OK; AWZ_ERROR_DATA when the XML is not an invoice the library can read;
 *    AWZ_ERROR_CONFORMANCE when the invoice breaks a rule of its profile, or the file does not meet
 *    PDF/A, and report_only is not set; AWZ_ERROR_INVALID_ARGUMENT when the profile is unknown or
 *    has no PDF form with CII (such as "peppol"), profiles_json is not valid, the level is not part
 *    3, the XML names no profile and profile is NULL, or the document already has an attachment
 *    with the file name of the profile; AWZ_ERROR_ENCRYPTION for an encrypted file opened without
 *    its key.
 */
AWZ_API awz_status AWZ_CALL awz_document_create_einvoice_profile(awz_document* document, const uint8_t* xml, size_t xml_length, const char* profile, const char* profiles_json, const awz_conformance_options* options, uint8_t** out_pdf, size_t* out_length, char** out_report, size_t* out_report_length);

/**
 * Reads the e-invoice attached to the document into the EN 16931 JSON form, and checks it.
 *
 * As PdfDocument.ReadEInvoice, then InvoiceJson.Write and EmbeddedEInvoice.Validate, in .NET. It
 * finds the attachment as awz_document_einvoice does. awz_document_einvoice returns the XML and a
 * summary; this call returns the data of the invoice, so a ZUGFeRD or Factur-X PDF can be booked
 * without a CII parser.
 *
 * @param document The document.
 * @param out_json Receives the result as JSON, UTF-8, or NULL when the document has no e-invoice:
 *    file_name, relationship, is_viewing_copy and visual_totals_match as for awz_document_einvoice,
 *    then the members of awz_einvoice_read_xml. warnings holds the warnings of the XML, then those
 *    about the PDF, such as a viewing copy. Free it with awz_free.
 * @param out_length Receives the number of bytes, without the NUL; 0 when there is no e-invoice.
 *    May be NULL.
 * @return AWZ_OK, also when there is no e-invoice; AWZ_ERROR_INVALID_ARGUMENT when out_json is
 *    NULL; AWZ_ERROR_DATA when an attachment with an e-invoice file name is not a readable invoice;
 *    AWZ_ERROR_PDF when it cannot be decoded or is too large; AWZ_ERROR_ENCRYPTION for an encrypted
 *    file opened without its key.
 */
AWZ_API awz_status AWZ_CALL awz_document_einvoice_read(awz_document* document, char** out_json, size_t* out_length);

/**
 * Opens a PDF file from memory.
 *
 * An encrypted file opens locked: its text, form fields, bookmarks, information, attachments and
 * metadata cannot be read, and the calls that read them return AWZ_ERROR_ENCRYPTION.
 * awz_document_security and awz_document_page_count still work. Open it with
 * awz_document_open_with_options and its password.
 *
 * @param data The file's bytes. The library copies them, so the caller may free them as soon as the
 *    call returns.
 * @param length The number of bytes.
 * @param out_document Receives the document handle. Free it with awz_document_free.
 * @return AWZ_OK; AWZ_ERROR_PDF when the bytes are not a readable PDF file.
 */
AWZ_API awz_status AWZ_CALL awz_document_open(const uint8_t* data, size_t length, awz_document** out_document);

/**
 * Opens a PDF file from disk.
 *
 * The file is read into memory at once and not kept open, so it may be replaced while the document
 * is open. An encrypted file opens locked, as with awz_document_open; use
 * awz_document_open_file_with_options and its password.
 *
 * @param path The path, NUL-terminated UTF-8.
 * @param out_document Receives the document handle. Free it with awz_document_free.
 * @return AWZ_OK; AWZ_ERROR_IO when the file cannot be read; AWZ_ERROR_PDF when it is not a
 *    readable PDF file.
 */
AWZ_API awz_status AWZ_CALL awz_document_open_file(const char* path, awz_document** out_document);

/**
 * Closes a document and frees its memory.
 *
 * Freeing a handle twice, or a handle of another kind, is reported through awz_last_error_message
 * and otherwise ignored. A valid or NULL handle leaves the last error as it is. A document that
 * pages were copied from or into (awz_document_insert_pages, awz_document_overlay_page,
 * awz_document_merge, awz_document_extract_pages) is linked to the other document, so the call also
 * waits for calls on that document to end.
 *
 * @param document The document, or NULL (then nothing happens).
 */
AWZ_API void AWZ_CALL awz_document_free(awz_document* document);

/**
 * Returns the number of pages.
 *
 * @param document The document.
 * @param out_count Receives the number of pages.
 * @return AWZ_OK or AWZ_ERROR_INVALID_HANDLE.
 */
AWZ_API awz_status AWZ_CALL awz_document_page_count(awz_document* document, int32_t* out_count);

/**
 * Extracts the text of the whole document or of one page, in reading order.
 *
 * Lines end with \n; columns are read one after another. Changes made through this API, such as
 * filled and flattened fields, are part of the text.
 *
 * @param document The document.
 * @param page The zero-based page index, or -1 for every page.
 * @param out_text Receives the text, NUL-terminated UTF-8. Free it with awz_free.
 * @param out_length Receives the length in bytes without the NUL; may be NULL.
 * @return AWZ_OK; AWZ_ERROR_INVALID_ARGUMENT for a page index out of range; AWZ_ERROR_ENCRYPTION
 *    for an encrypted file opened without its password.
 */
AWZ_API awz_status AWZ_CALL awz_document_extract_text(awz_document* document, int32_t page, char** out_text, size_t* out_length);

/**
 * Lists the form fields as JSON.
 *
 * @param document The document.
 * @param out_json Receives a JSON array, NUL-terminated UTF-8, with one object per field: {"name":
 *    "applicant.name", "kind": "text", "values": ["Ada"]}. Kinds are text, checkbox, radio,
 *    combobox, listbox, pushbutton and signature. Free it with awz_free.
 * @param out_length Receives the length in bytes without the NUL; may be NULL.
 * @return AWZ_OK; AWZ_ERROR_INVALID_HANDLE; AWZ_ERROR_ENCRYPTION for an encrypted file opened
 *    without its key. A document without a form gives [].
 */
AWZ_API awz_status AWZ_CALL awz_document_form_fields(awz_document* document, char** out_json, size_t* out_length);

/**
 * Adds a text field with one widget to a page.
 *
 * The field uses Helvetica, sized to fit, with a grey border.
 *
 * @param document The document.
 * @param name The fully qualified field name, NUL-terminated UTF-8; periods create parent fields,
 *    as in applicant.name.
 * @param page The zero-based page index.
 * @param left The left edge in points, from the left of the page.
 * @param bottom The bottom edge in points, from the bottom of the page.
 * @param right The right edge in points.
 * @param top The top edge in points.
 * @return AWZ_OK; AWZ_ERROR_INVALID_ARGUMENT when the name is empty or used, the page does not
 *    exist or the rectangle is empty; AWZ_ERROR_ENCRYPTION when the document was opened locked
 *    (encrypted, without its key).
 */
AWZ_API awz_status AWZ_CALL awz_document_add_text_field(awz_document* document, const char* name, int32_t page, double left, double bottom, double right, double top);

/**
 * Adds a check box with one widget to a page, unchecked, with the on state Yes.
 *
 * @param document The document.
 * @param name The fully qualified field name, NUL-terminated UTF-8.
 * @param page The zero-based page index.
 * @param left The left edge in points, from the left of the page.
 * @param bottom The bottom edge in points, from the bottom of the page.
 * @param right The right edge in points.
 * @param top The top edge in points.
 * @return AWZ_OK; AWZ_ERROR_INVALID_ARGUMENT when the name is empty or used, the page does not
 *    exist or the rectangle is empty; AWZ_ERROR_ENCRYPTION when the document was opened locked
 *    (encrypted, without its key).
 */
AWZ_API awz_status AWZ_CALL awz_document_add_check_box(awz_document* document, const char* name, int32_t page, double left, double bottom, double right, double top);

/**
 * Sets the value of one form field.
 *
 * The field's appearance is regenerated at once, so every viewer shows the new value.
 *
 * @param document The document.
 * @param name The fully qualified field name, NUL-terminated UTF-8.
 * @param value The value, NUL-terminated UTF-8, or NULL to clear the field. Check boxes take true,
 *    yes, x, 1 or their export value to check and false, no, 0 or Off to uncheck; choice and radio
 *    fields take an option.
 * @return AWZ_OK; AWZ_ERROR_NOT_FOUND when the form has no such field; AWZ_ERROR_INVALID_ARGUMENT
 *    when the value does not suit the field; AWZ_ERROR_ENCRYPTION when the document was opened
 *    locked (encrypted, without its key).
 */
AWZ_API awz_status AWZ_CALL awz_document_set_field(awz_document* document, const char* name, const char* value);

/**
 * Fills several form fields from a JSON object.
 *
 * @param document The document.
 * @param json A JSON object, NUL-terminated UTF-8, from fully qualified field names to values:
 *    strings, numbers, true/false for check boxes, null to clear, or an array of strings for a list
 *    box or combo box (several only for a multi-select list box; [] clears the selection). Each
 *    value is applied as awz_document_set_field applies it.
 * @param out_filled Receives the number of fields filled; may be NULL.
 * @param out_unknown Receives the number of names the form has no fillable field for; those are
 *    skipped. May be NULL.
 * @return AWZ_OK; AWZ_ERROR_DATA when the JSON is not an object of such values (an array must not
 *    hold null, objects or arrays); AWZ_ERROR_INVALID_ARGUMENT when a value does not suit its
 *    field, such as an array for a text field or check box, or several values for a single-select
 *    field (fields before it are already set). AWZ_ERROR_ENCRYPTION when the document was opened
 *    locked (encrypted, without its key).
 */
AWZ_API awz_status AWZ_CALL awz_document_fill_form(awz_document* document, const char* json, int32_t* out_filled, int32_t* out_unknown);

/**
 * Flattens the form: every field's current appearance becomes page content and the fields are
 * removed.
 *
 * @param document The document.
 * @param out_flattened Receives the number of fields flattened; may be NULL.
 * @return AWZ_OK or AWZ_ERROR_INVALID_HANDLE. AWZ_ERROR_ENCRYPTION when the document was opened
 *    locked (encrypted, without its key). A document without a form flattens nothing.
 */
AWZ_API awz_status AWZ_CALL awz_document_flatten_form(awz_document* document, int32_t* out_flattened);

/**
 * Saves the document to memory.
 *
 * The file is written in full (not as an incremental update); the same document gives the same
 * bytes.
 *
 * @param document The document; it stays open and can be changed and saved again.
 * @param out_pdf Receives the PDF bytes. Free them with awz_free.
 * @param out_length Receives the number of bytes.
 * @return AWZ_OK or AWZ_ERROR_INVALID_HANDLE; AWZ_ERROR_ENCRYPTION when the document was opened
 *    locked (encrypted, without its key).
 */
AWZ_API awz_status AWZ_CALL awz_document_save(awz_document* document, uint8_t** out_pdf, size_t* out_length);

/**
 * Saves the document to a file, replacing it.
 *
 * @param document The document; it stays open.
 * @param path The path, NUL-terminated UTF-8. Saving over the file the document came from is safe.
 * @return AWZ_OK; AWZ_ERROR_IO when the file cannot be written; AWZ_ERROR_ENCRYPTION when the
 *    document was opened locked (encrypted, without its key).
 */
AWZ_API awz_status AWZ_CALL awz_document_save_file(awz_document* document, const char* path);

/**
 * Creates an empty document without pages.
 *
 * Add pages with awz_document_insert_pages or awz_document_insert_blank_page.
 *
 * @param out_document Receives the document handle. Free it with awz_document_free.
 * @return AWZ_OK.
 */
AWZ_API awz_status AWZ_CALL awz_document_new(awz_document** out_document);

/**
 * Creates a new document with every page of several documents, in order.
 *
 * As PdfDocument.Merge in .NET: bookmarks, links, form fields, layers, tags and document-level
 * attachments are copied too.
 *
 * @param documents The documents to merge; they are not changed. The same handle may appear more
 *    than once.
 * @param count The number of handles in documents, 1 or more.
 * @param out_document Receives the merged document. Free it with awz_document_free.
 * @return AWZ_OK; AWZ_ERROR_INVALID_ARGUMENT when count is less than 1; AWZ_ERROR_ENCRYPTION when a
 *    document was opened locked (encrypted, without its key).
 */
AWZ_API awz_status AWZ_CALL awz_document_merge(awz_document* const* documents, int32_t count, awz_document** out_document);

/**
 * Creates a new document with a run of pages of this one, for example to split it.
 *
 * As PdfDocument.ExtractPages in .NET. Document-level attachments are copied too.
 *
 * @param document The document; it is not changed.
 * @param first The zero-based index of the first page.
 * @param count The number of pages, 1 or more.
 * @param out_document Receives the new document. Free it with awz_document_free.
 * @return AWZ_OK; AWZ_ERROR_INVALID_ARGUMENT when the pages are not all in the document;
 *    AWZ_ERROR_ENCRYPTION when the document was opened locked (encrypted, without its key).
 */
AWZ_API awz_status AWZ_CALL awz_document_extract_pages(awz_document* document, int32_t first, int32_t count, awz_document** out_document);

/**
 * Copies a run of pages of a document into this one.
 *
 * As PdfPageCollection.Insert in .NET. Links between the copied pages keep working. Objects copied
 * from source once are reused by later copies from it. Either document may be freed while the other
 * is in use on another thread.
 *
 * @param document The document to copy into.
 * @param index Where the copies go, from 0 to the page count; the page count appends them.
 * @param source The document to copy from; it is not changed. It may be document itself, to
 *    duplicate pages.
 * @param first The zero-based index of the first page in source.
 * @param count The number of pages, 1 or more.
 * @return AWZ_OK; AWZ_ERROR_INVALID_ARGUMENT when index or the pages are out of range;
 *    AWZ_ERROR_ENCRYPTION when a document was opened locked (encrypted, without its key).
 */
AWZ_API awz_status AWZ_CALL awz_document_insert_pages(awz_document* document, int32_t index, awz_document* source, int32_t first, int32_t count);

/**
 * Inserts an empty page.
 *
 * @param document The document.
 * @param index Where the page goes, from 0 to the page count.
 * @param width The width in points, up to 14400.
 * @param height The height in points, up to 14400.
 * @return AWZ_OK; AWZ_ERROR_INVALID_ARGUMENT when index is out of range or a size is not valid.
 */
AWZ_API awz_status AWZ_CALL awz_document_insert_blank_page(awz_document* document, int32_t index, double width, double height);

/**
 * Removes a run of pages, with their form fields and annotations.
 *
 * As PdfPageCollection.RemoveRange in .NET: links, named destinations and bookmarks to the removed
 * pages are removed too.
 *
 * @param document The document.
 * @param first The zero-based index of the first page.
 * @param count The number of pages, 1 or more.
 * @return AWZ_OK; AWZ_ERROR_INVALID_ARGUMENT when the pages are not all in the document.
 */
AWZ_API awz_status AWZ_CALL awz_document_remove_pages(awz_document* document, int32_t first, int32_t count);

/**
 * Moves a page to another position.
 *
 * @param document The document.
 * @param from The page's current zero-based index.
 * @param to Its index afterwards.
 * @return AWZ_OK; AWZ_ERROR_INVALID_ARGUMENT when an index is out of range.
 */
AWZ_API awz_status AWZ_CALL awz_document_move_page(awz_document* document, int32_t from, int32_t to);

/**
 * Turns one page or every page by a further multiple of 90 degrees.
 *
 * As PdfPage.Rotate in .NET.
 *
 * @param document The document.
 * @param page The zero-based page index, or -1 for every page.
 * @param degrees The angle to add: a multiple of 90, clockwise when positive.
 * @return AWZ_OK; AWZ_ERROR_INVALID_ARGUMENT when the page does not exist or the angle is not a
 *    multiple of 90.
 */
AWZ_API awz_status AWZ_CALL awz_document_rotate_page(awz_document* document, int32_t page, int32_t degrees);

/**
 * Returns the size and rotation of a page as a viewer shows it.
 *
 * @param document The document.
 * @param page The zero-based page index.
 * @param out_width Receives the width in points, with the rotation applied; may be NULL.
 * @param out_height Receives the height in points, with the rotation applied; may be NULL.
 * @param out_rotation Receives the clockwise rotation: 0, 90, 180 or 270; may be NULL.
 * @return AWZ_OK; AWZ_ERROR_INVALID_ARGUMENT when the page does not exist.
 */
AWZ_API awz_status AWZ_CALL awz_document_page_info(awz_document* document, int32_t page, double* out_width, double* out_height, int32_t* out_rotation);

/**
 * Lists the bookmarks (the outline) as JSON.
 *
 * As PdfOutline.All in .NET: up to 256 levels are listed and deeper ones are left out. A bookmark
 * that a damaged file links from several places, or in a cycle, is listed once.
 * awz_document_set_outline takes the result back unchanged.
 *
 * @param document The document.
 * @param out_json Receives a JSON array, NUL-terminated UTF-8, with one object per top-level
 *    bookmark: {"title": "Terms", "page": 2, "uri": null, "open": false, "bold": false, "italic":
 *    false, "children": []}. page is the zero-based target page, or null; uri is the web address a
 *    bookmark opens, or null. Free it with awz_free.
 * @param out_length Receives the length in bytes without the NUL; may be NULL.
 * @return AWZ_OK; AWZ_ERROR_PDF when the outline has more than 1048576 bookmarks;
 *    AWZ_ERROR_ENCRYPTION for an encrypted file opened without its key. A document without
 *    bookmarks gives [].
 */
AWZ_API awz_status AWZ_CALL awz_document_outline(awz_document* document, char** out_json, size_t* out_length);

/**
 * Replaces the bookmarks (the outline) with the ones in a JSON array.
 *
 * @param document The document.
 * @param json A JSON array, NUL-terminated UTF-8, in the shape awz_document_outline returns. Each
 *    object needs title; page (a zero-based page index), uri, open, bold, italic and children are
 *    optional, and a bookmark takes page or uri, not both. Bookmarks nest up to 256 levels. []
 *    removes every bookmark.
 * @return AWZ_OK; AWZ_ERROR_DATA when the JSON does not have this shape, such as an unknown key or
 *    more than 256 levels; AWZ_ERROR_INVALID_ARGUMENT when a page does not exist. The bookmarks
 *    stay as they were after an error. AWZ_ERROR_ENCRYPTION when the document was opened locked
 *    (encrypted, without its key).
 */
AWZ_API awz_status AWZ_CALL awz_document_set_outline(awz_document* document, const char* json);

/**
 * Returns the document information as JSON.
 *
 * As PdfDocument.Info in .NET. lang is the document language of the catalog, or the first tag of
 * dc:language in the XMP metadata when the catalog has none. The other keys come from the document
 * information dictionary, or from the XMP metadata when the dictionary does not have them. created
 * is /CreationDate or xmp:CreateDate; modified is /ModDate or xmp:ModifyDate. A date the file
 * writes in a form that cannot be read is null.
 *
 * @param document The document.
 * @param out_json Receives a JSON object, NUL-terminated UTF-8, with the keys title, author,
 *    subject, keywords, creator, producer, lang, created and modified. Each value is a string, or
 *    null when the document does not have it. The dates are ISO 8601 text to the second, such as
 *    "2026-11-07T12:00:00Z", with Z for UTC or the offset the file gives, such as +02:00. Free it
 *    with awz_free.
 * @param out_length Receives the length in bytes without the NUL; may be NULL.
 * @return AWZ_OK; AWZ_ERROR_INVALID_HANDLE; AWZ_ERROR_ENCRYPTION for an encrypted file opened
 *    without its key.
 */
AWZ_API awz_status AWZ_CALL awz_document_info(awz_document* document, char** out_json, size_t* out_length);

/**
 * Changes the document information from a JSON object.
 *
 * As PdfDocument.Info.Update in .NET. When the file has an XMP metadata stream, the matching XMP
 * properties change too (dc:title, dc:creator, xmp:CreateDate, xmp:ModifyDate, dc:language for lang
 * and the others), so a PDF/A file, such as an e-invoice, stays consistent. A file without XMP
 * metadata does not get any. The dates change only through created and modified, so the same calls
 * give the same bytes.
 *
 * @param document The document.
 * @param json A JSON object, NUL-terminated UTF-8, with some of the keys awz_document_info returns.
 *    created and modified, the creation and modification dates, are ISO 8601 text such as
 *    "2026-11-07T12:00:00Z"; a date without an offset is UTC. A string sets a value; null removes
 *    it. Keys that are left out keep their values.
 * @return AWZ_OK; AWZ_ERROR_DATA when the JSON is not such an object, such as an unknown key, a
 *    number or a created or modified that is not a date. AWZ_ERROR_ENCRYPTION when the document was
 *    opened locked (encrypted, without its key). Nothing changes after an error.
 */
AWZ_API awz_status AWZ_CALL awz_document_set_info(awz_document* document, const char* json);

/**
 * Lists the document-level attachments (embedded files) as JSON.
 *
 * @param document The document.
 * @param out_json Receives a JSON array, NUL-terminated UTF-8, with one object per file: {"name":
 *    "data.csv", "mime_type": "text/csv", "size": 1200, "description": null}. size is the number of
 *    bytes, or null when the file does not say. Free it with awz_free.
 * @param out_length Receives the length in bytes without the NUL; may be NULL.
 * @return AWZ_OK; AWZ_ERROR_INVALID_HANDLE; AWZ_ERROR_ENCRYPTION for an encrypted file opened
 *    without its key. A document without attachments gives [].
 */
AWZ_API awz_status AWZ_CALL awz_document_attachments(awz_document* document, char** out_json, size_t* out_length);

/**
 * Embeds a file in the document, at document level.
 *
 * As PdfAttachmentCollection.Add in .NET. No dates are stored, so the same calls give the same
 * bytes.
 *
 * @param document The document.
 * @param name The file name, NUL-terminated UTF-8, such as data.csv. It must not be used by another
 *    attachment.
 * @param data The bytes of the file. The library copies them. It may be NULL when length is 0.
 * @param length The number of bytes.
 * @param mime_type The MIME type, such as text/csv, or NULL to guess it from the name.
 * @param description The description viewers show, or NULL for none.
 * @return AWZ_OK; AWZ_ERROR_INVALID_ARGUMENT when the name is empty or used, or the file is too
 *    large; AWZ_ERROR_ENCRYPTION when the document was opened locked (encrypted, without its key).
 */
AWZ_API awz_status AWZ_CALL awz_document_add_attachment(awz_document* document, const char* name, const uint8_t* data, size_t length, const char* mime_type, const char* description);

/**
 * Reads the bytes of a document-level attachment.
 *
 * @param document The document.
 * @param name The file name, NUL-terminated UTF-8.
 * @param out_data Receives the bytes. Free them with awz_free.
 * @param out_length Receives the number of bytes.
 * @return AWZ_OK; AWZ_ERROR_NOT_FOUND when no attachment has this name; AWZ_ERROR_INVALID_ARGUMENT
 *    when the file is not embedded, or is encrypted (as an attachment alone can be) and the
 *    document was opened without its password; AWZ_ERROR_PDF when the stored file is damaged or
 *    larger than the document's limits allow; AWZ_ERROR_ENCRYPTION for an encrypted file opened
 *    without its key, when the whole file is locked.
 */
AWZ_API awz_status AWZ_CALL awz_document_attachment_data(awz_document* document, const char* name, uint8_t** out_data, size_t* out_length);

/**
 * Removes a document-level attachment.
 *
 * @param document The document.
 * @param name The file name, NUL-terminated UTF-8.
 * @return AWZ_OK; AWZ_ERROR_NOT_FOUND when no attachment has this name; AWZ_ERROR_ENCRYPTION when
 *    the document was opened locked (encrypted, without its key).
 */
AWZ_API awz_status AWZ_CALL awz_document_remove_attachment(awz_document* document, const char* name);

/**
 * Places a line of text on one page or every page: a watermark, a "COPY" mark or a page label.
 *
 * As PdfPage.Stamp in .NET. Positions refer to the page as shown, so the text stays upright on
 * turned pages. Standard fonts show Latin-1 text (WinAnsi). With page -1 the pages are stamped one
 * after another, so an error on a later page leaves the pages before it stamped. The text and the
 * font are checked before the first page changes.
 *
 * @param document The document.
 * @param page The zero-based page index, or -1 for every page.
 * @param text The text, one line of NUL-terminated UTF-8.
 * @param options The font, size, colour, opacity, rotation and position, and whether the text goes
 *    above or below the page content; NULL for 12 point black Helvetica in the centre, on top.
 * @return AWZ_OK; AWZ_ERROR_INVALID_ARGUMENT when the page does not exist, an option is not valid,
 *    the text has a line break or the font cannot show a character; AWZ_ERROR_ENCRYPTION when the
 *    document was opened locked (encrypted, without its key).
 */
AWZ_API awz_status AWZ_CALL awz_document_stamp(awz_document* document, int32_t page, const char* text, const awz_stamp_options* options);

/**
 * Draws a page of another document over or under one page or every page, such as a letterhead or a
 * stamp.
 *
 * As PdfPage.OverlayPage and PdfPage.UnderlayPage in .NET. The drawn page keeps its look, but not
 * its annotations, fields or links. With page -1 the pages are changed one after another, so an
 * error on a later page leaves the pages before it changed.
 *
 * @param document The document to draw on.
 * @param page The zero-based page index, or -1 for every page.
 * @param source The document with the page to draw; it may be document itself.
 * @param source_page The zero-based index of the page in source.
 * @param behind Non-zero to draw it under the page content; zero to draw it on top.
 * @return AWZ_OK; AWZ_ERROR_INVALID_ARGUMENT when a page does not exist; AWZ_ERROR_ENCRYPTION when
 *    a document was opened locked (encrypted, without its key).
 */
AWZ_API awz_status AWZ_CALL awz_document_overlay_page(awz_document* document, int32_t page, awz_document* source, int32_t source_page, int32_t behind);

/**
 * Saves the document to memory as a small file, without any loss.
 *
 * As PdfDocumentSaveOptions.Optimized in .NET: objects that nothing uses are removed, and objects
 * are packed into compressed object streams. Such a file needs PDF 1.5 or later to read.
 *
 * @param document The document; it stays open.
 * @param out_pdf Receives the PDF bytes. Free them with awz_free.
 * @param out_length Receives the number of bytes.
 * @return AWZ_OK or AWZ_ERROR_INVALID_HANDLE; AWZ_ERROR_ENCRYPTION when the document was opened
 *    locked (encrypted, without its key).
 */
AWZ_API awz_status AWZ_CALL awz_document_save_optimized(awz_document* document, uint8_t** out_pdf, size_t* out_length);

/**
 * Saves the document to memory as small as needed to fit a size, if it can: first without loss,
 * then with images stored with fewer pixels.
 *
 * As PdfOptimize.ToSize in .NET, with its default image scales.
 *
 * @param document The document; it is not changed.
 * @param max_bytes The size to reach, in bytes, 1 or more.
 * @param out_pdf Receives the smallest file the library made, which may be larger than max_bytes.
 *    Free it with awz_free.
 * @param out_length Receives the number of bytes.
 * @param out_reached Receives 1 when the file fits max_bytes, else 0; may be NULL.
 * @return AWZ_OK, also when the size is not reached; AWZ_ERROR_INVALID_ARGUMENT when max_bytes is
 *    0; AWZ_ERROR_ENCRYPTION when the document was opened locked (encrypted, without its key).
 */
AWZ_API awz_status AWZ_CALL awz_document_shrink(awz_document* document, size_t max_bytes, uint8_t** out_pdf, size_t* out_length, int32_t* out_reached);

/**
 * Creates a new document with every page of several documents, in order, with import options.
 *
 * As PdfDocument.Merge with PdfImportOptions in .NET.
 *
 * @param documents The documents to merge; they are not changed. The same handle may appear more
 *    than once.
 * @param count The number of handles in documents, 1 or more.
 * @param options How form fields, links, layers, tags, annotations, bookmarks and attachments are
 *    copied; NULL for the defaults, as awz_document_merge.
 * @param out_document Receives the merged document. Free it with awz_document_free.
 * @param out_report Receives what the copy changed as JSON, NUL-terminated UTF-8:
 *    {"pages_imported": 4, "objects_copied": 120, "objects_shared": 8, "changes": [{"kind":
 *    "field_renamed", "page": 2, "description": "..."}]}. kind is one of field_renamed,
 *    field_merged, field_dropped, link_dropped, annotation_dropped, layer_merged, layer_added,
 *    structure_dropped, named_destination_resolved and signature_cleared. Free it with awz_free.
 *    May be NULL.
 * @param out_report_length Receives the length of the report in bytes without the NUL; may be NULL.
 * @return AWZ_OK; AWZ_ERROR_INVALID_ARGUMENT when count is less than 1, an option is not valid, or
 *    a field name is used twice with AWZ_FIELD_CONFLICT_FAIL; AWZ_ERROR_ENCRYPTION when a document
 *    was opened locked (encrypted, without its key).
 */
AWZ_API awz_status AWZ_CALL awz_document_merge_with(awz_document* const* documents, int32_t count, const awz_import_options* options, awz_document** out_document, char** out_report, size_t* out_report_length);

/**
 * Creates a new document with a run of pages of this one, with import options.
 *
 * As PdfDocument.ExtractPages with PdfImportOptions in .NET. With the runs of
 * awz_document_outline_parts it makes the parts of PdfDocument.SplitByOutline.
 *
 * @param document The document; it is not changed.
 * @param first The zero-based index of the first page.
 * @param count The number of pages, 1 or more.
 * @param options How form fields, links, layers, tags, annotations, bookmarks and attachments are
 *    copied; NULL for the defaults, as awz_document_extract_pages.
 * @param out_document Receives the new document. Free it with awz_document_free.
 * @return AWZ_OK; AWZ_ERROR_INVALID_ARGUMENT when the pages are not all in the document or an
 *    option is not valid; AWZ_ERROR_ENCRYPTION when the document was opened locked (encrypted,
 *    without its key).
 */
AWZ_API awz_status AWZ_CALL awz_document_extract_pages_with(awz_document* document, int32_t first, int32_t count, const awz_import_options* options, awz_document** out_document);

/**
 * Copies a run of pages of a document into this one, with import options.
 *
 * As PdfPageCollection.Insert with PdfImportOptions in .NET.
 *
 * @param document The document to copy into.
 * @param index Where the copies go, from 0 to the page count; the page count appends them.
 * @param source The document to copy from; it is not changed. It may be document itself, to
 *    duplicate pages.
 * @param first The zero-based index of the first page in source.
 * @param count The number of pages, 1 or more.
 * @param options How form fields, links, layers, tags and annotations are copied; NULL for the
 *    defaults, as awz_document_insert_pages.
 * @param out_report Receives what the copy changed as JSON, in the shape of
 *    awz_document_merge_with. Free it with awz_free. May be NULL.
 * @param out_report_length Receives the length of the report in bytes without the NUL; may be NULL.
 * @return AWZ_OK; AWZ_ERROR_INVALID_ARGUMENT when index or the pages are out of range, an option is
 *    not valid, or a field name is used twice with AWZ_FIELD_CONFLICT_FAIL; AWZ_ERROR_ENCRYPTION
 *    when a document was opened locked (encrypted, without its key).
 */
AWZ_API awz_status AWZ_CALL awz_document_insert_pages_with(awz_document* document, int32_t index, awz_document* source, int32_t first, int32_t count, const awz_import_options* options, char** out_report, size_t* out_report_length);

/**
 * Puts the pages in a new order.
 *
 * As PdfPageCollection.Reorder in .NET.
 *
 * @param document The document.
 * @param order For each new position, the current zero-based index of the page that goes there:
 *    every index from 0 to the page count - 1, once each.
 * @param count The number of values in order: the page count.
 * @return AWZ_OK; AWZ_ERROR_INVALID_ARGUMENT when order is NULL, count is not the page count or an
 *    index is missing, repeated or out of range. The order stays as it was after an error.
 */
AWZ_API awz_status AWZ_CALL awz_document_reorder_pages(awz_document* document, const int32_t* order, int32_t count);

/**
 * Lists the parts a split by bookmarks makes, as runs of pages.
 *
 * As PdfDocument.SplitByOutline in .NET, without making the documents: pass each run to
 * awz_document_extract_pages_with for the same parts. Each part runs from the page its bookmark
 * goes to up to the page of the next one. Bookmarks that go to no page are skipped; when several go
 * to the same page, the first one names the part. A document without such bookmarks gives one part
 * with every page, and a document without pages gives [].
 *
 * @param document The document; it is not changed.
 * @param level The outline level to split at: 1 for the top-level bookmarks, 2 for their children,
 *    and so on.
 * @param out_json Receives a JSON array, NUL-terminated UTF-8, with one object per part in page
 *    order: {"name": "Terms", "first": 2, "count": 3}. name is the bookmark title, or null for the
 *    pages before the first bookmark. Free it with awz_free.
 * @param out_length Receives the length in bytes without the NUL; may be NULL.
 * @return AWZ_OK; AWZ_ERROR_INVALID_ARGUMENT when level is less than 1; AWZ_ERROR_ENCRYPTION for an
 *    encrypted file opened without its key.
 */
AWZ_API awz_status AWZ_CALL awz_document_outline_parts(awz_document* document, int32_t level, char** out_json, size_t* out_length);

/**
 * Places a line of text in an embedded font on one page or every page, for text that the standard
 * fonts cannot show.
 *
 * As PdfPage.Stamp with a PdfTextStamp whose Font is a PdfEmbeddedFont in .NET. All the pages of
 * one call share one font subset. The text is shaped (kerning and ligatures), so the font can show
 * any script it has glyphs for. With page -1 the pages are stamped one after another; the text and
 * the font are checked before the first page changes.
 *
 * @param document The document.
 * @param page The zero-based page index, or -1 for every page.
 * @param text The text, one line of NUL-terminated UTF-8.
 * @param font The bytes of a TrueType or OpenType font file. The library copies them and embeds the
 *    glyphs the text uses.
 * @param font_length The number of bytes.
 * @param options The size, colour, opacity, rotation and position, as for awz_document_stamp; NULL
 *    for 12 point black text in the centre, on top. Its font field must be NULL.
 * @return AWZ_OK; AWZ_ERROR_INVALID_ARGUMENT when the page does not exist, an option is not valid,
 *    options names a standard font, the text has a line break or the font has no glyph for a
 *    character; AWZ_ERROR_DATA when the font cannot be read; AWZ_ERROR_ENCRYPTION when the document
 *    was opened locked (encrypted, without its key).
 */
AWZ_API awz_status AWZ_CALL awz_document_stamp_with_font(awz_document* document, int32_t page, const char* text, const uint8_t* font, size_t font_length, const awz_stamp_options* options);

/**
 * Embeds a file with a preset, on a page, as an icon or in a portfolio folder.
 *
 * As AttachmentPresets with PdfAttachmentCollection.Add, PdfPage.AssociatedFiles.Add and
 * PdfPage.AddFileAttachment in .NET. No dates are stored, so the same calls give the same bytes.
 * With a page and a width and height the file shows as an icon that opens it; with a page alone it
 * is an associated file of the page (its /AF array), which PDF/A-3 uses to tie data to a page. A
 * folder makes the document a portfolio.
 *
 * @param document The document.
 * @param name The file name, NUL-terminated UTF-8, such as data.csv. It may be NULL for
 *    AWZ_ATTACHMENT_PRESET_ORIGINAL_EMAIL and AWZ_ATTACHMENT_PRESET_EINVOICE, which have a default
 *    name. A document-level name must not be used by another attachment.
 * @param data The bytes of the file. The library copies them. It may be NULL when length is 0.
 * @param length The number of bytes.
 * @param options The preset, the relationship, the MIME type, the description, and the page or the
 *    folder; NULL for a plain document-level file, as awz_document_add_attachment.
 * @return AWZ_OK; AWZ_ERROR_INVALID_ARGUMENT when the name is missing, empty or used, the file is
 *    too large, the page does not exist, an option is not valid or the file breaks a rule of its
 *    preset; AWZ_ERROR_ENCRYPTION when the document was opened locked (encrypted, without its key).
 */
AWZ_API awz_status AWZ_CALL awz_document_add_attachment_with(awz_document* document, const char* name, const uint8_t* data, size_t length, const awz_attachment_options* options);

/**
 * Returns the portfolio settings of the document as JSON.
 *
 * As PdfDocument.Portfolio in .NET. awz_document_set_portfolio takes the result back without the
 * portfolio key.
 *
 * @param document The document.
 * @param out_json Receives a JSON object, NUL-terminated UTF-8: {"portfolio": true, "view":
 *    "details", "initial_file": null, "fields": [{"key": "amount", "name": "Amount", "type":
 *    "number", "visible": true, "editable": false}], "sort": [{"key": "amount", "ascending":
 *    false}], "folders": ["2026", "2026/October"]}. view is details, tile or hidden; type is text,
 *    number, date, file_name, description, modified, created, size or compressed_size. fields come
 *    in column order, and folders list parents before children. A document that is not a portfolio
 *    gives {"portfolio": false} with the other keys empty. Free it with awz_free.
 * @param out_length Receives the length in bytes without the NUL; may be NULL.
 * @return AWZ_OK; AWZ_ERROR_INVALID_HANDLE; AWZ_ERROR_ENCRYPTION for an encrypted file opened
 *    without its key.
 */
AWZ_API awz_status AWZ_CALL awz_document_portfolio(awz_document* document, char** out_json, size_t* out_length);

/**
 * Makes the document a portfolio (a PDF collection) and sets its view, columns, sort order and
 * folders, or makes it an ordinary document again.
 *
 * As PdfPortfolio.Enable, AddField, SortBy and AddFolder in .NET. Text, number and date columns
 * show the metadata of each file under the column key. Add files to a folder with the folder field
 * of awz_attachment_options.
 *
 * @param document The document.
 * @param json A JSON object, NUL-terminated UTF-8, with some of the keys awz_document_portfolio
 *    returns: view, initial_file, fields, sort and folders. view is details, tile or hidden; when
 *    it is left out, a portfolio keeps its view and another document gets details. fields replaces
 *    every column; each object needs key, name and type, and visible (true) and editable (false)
 *    are optional. sort replaces the sort order; each object needs key, and ascending (true) is
 *    optional; each key must name a column: one of fields when the call gives fields, else a column
 *    the portfolio has. folders adds the folders that are missing; a path such as 2026/October
 *    creates its parents too. Keys that are left out keep their values. The JSON text null makes
 *    the document an ordinary document; the attachments stay.
 * @return AWZ_OK; AWZ_ERROR_DATA when the JSON does not have this shape, such as an unknown key, an
 *    unknown view or type, a column key that is Type or is given twice, a sort key that names no
 *    column, more than 4096 entries in a list, or folders past the 10,000 a portfolio holds (the
 *    root included); AWZ_ERROR_ENCRYPTION when the document was opened locked (encrypted, without
 *    its key). Nothing changes after an error.
 */
AWZ_API awz_status AWZ_CALL awz_document_set_portfolio(awz_document* document, const char* json);

/**
 * Saves the document to memory as small as needed to fit a size, if it can, with the image scales
 * of the options.
 *
 * As PdfOptimize.ToSize with PdfShrinkOptions in .NET: first without loss, then with images stored
 * with fewer pixels, one scale after another.
 *
 * @param document The document; it is not changed.
 * @param max_bytes The size to reach, in bytes, 1 or more.
 * @param options The image scales to try and the smallest image size; NULL for the defaults, as
 *    awz_document_shrink.
 * @param out_pdf Receives the smallest file the library made, which may be larger than max_bytes.
 *    Free it with awz_free.
 * @param out_length Receives the number of bytes.
 * @param out_reached Receives 1 when the file fits max_bytes, else 0; may be NULL.
 * @param out_scale Receives the image scale of the file, 1 when no image was made smaller; may be
 *    NULL.
 * @return AWZ_OK, also when the size is not reached; AWZ_ERROR_INVALID_ARGUMENT when max_bytes is 0
 *    or an option is not valid; AWZ_ERROR_ENCRYPTION when the document was opened locked
 *    (encrypted, without its key).
 */
AWZ_API awz_status AWZ_CALL awz_document_shrink_with(awz_document* document, size_t max_bytes, const awz_shrink_options* options, uint8_t** out_pdf, size_t* out_length, int32_t* out_reached, double* out_scale);

/**
 * Opens a PDF file from memory, with a password or a certificate for an encrypted file.
 *
 * As PdfDocument.Open with PdfOpenOptions.Password, Certificate and AllowLegacyEncryption in .NET.
 * The user password gives the permissions of the file, and the owner password gives every
 * permission. awz_document_security tells which one opened the file. Unlike awz_document_open, this
 * call never returns a locked document, whose pages and text cannot be read: also with NULL
 * options, a file that needs a password gives AWZ_ERROR_ENCRYPTION. A file without encryption opens
 * as with awz_document_open, whatever the options say.
 *
 * @param data The file's bytes. The library copies them, so the caller may free them as soon as the
 *    call returns.
 * @param length The number of bytes.
 * @param options The password or the certificate; NULL tries the empty password and no certificate.
 *    The library reads the options during the call only. It clears its copies of the open password
 *    and of the PKCS#12 password, and frees the certificate and its key, when the call ends.
 * @param out_document Receives the document handle. Free it with awz_document_free.
 * @return AWZ_OK; AWZ_ERROR_ENCRYPTION when the file is encrypted and the options do not open it: a
 *    wrong or missing password, no certificate the file is encrypted for, or an old cipher without
 *    allow_legacy_encryption; AWZ_ERROR_DATA when the PKCS#12 file cannot be read; AWZ_ERROR_PDF
 *    when the bytes are not a readable PDF file.
 */
AWZ_API awz_status AWZ_CALL awz_document_open_with_options(const uint8_t* data, size_t length, const awz_open_options* options, awz_document** out_document);

/**
 * Opens a PDF file from disk, with a password or a certificate for an encrypted file.
 *
 * The file is read into memory at once and not kept open.
 *
 * @param path The path, NUL-terminated UTF-8.
 * @param options The password or the certificate; NULL tries the empty password and no certificate.
 *    The library reads the options during the call only, as for awz_document_open_with_options.
 * @param out_document Receives the document handle. Free it with awz_document_free.
 * @return AWZ_OK; AWZ_ERROR_IO when the file cannot be read; the other statuses as for
 *    awz_document_open_with_options.
 */
AWZ_API awz_status AWZ_CALL awz_document_open_file_with_options(const char* path, const awz_open_options* options, awz_document** out_document);

/**
 * Returns the encryption of the document and what opening it allows, as JSON.
 *
 * As PdfFile.Security in .NET. A file without encryption gives encrypted false, null for handler
 * and algorithm, and every permission. A file opened with the user password has owner_access false
 * and the permissions the file grants. Permissions are a request to the viewer, not a lock: the
 * library does not enforce them when it reads a file.
 *
 * @param document The document.
 * @param out_json Receives a JSON object, NUL-terminated UTF-8: encrypted, handler (standard,
 *    public_key, unknown or null), algorithm (aes-256, aes-128, rc4, unknown or null), key_length,
 *    revision, legacy, encrypt_metadata, attachments_only, unlocked, owner_access, permissions (the
 *    AWZ_PERMISSION_* bits) and allowed (their names, such as print). Free it with awz_free.
 * @param out_length Receives the length in bytes, without the NUL; may be NULL.
 * @return AWZ_OK or AWZ_ERROR_INVALID_HANDLE.
 */
AWZ_API awz_status AWZ_CALL awz_document_security(awz_document* document, char** out_json, size_t* out_length);

/**
 * Saves the document to memory with a new AES-256 password encryption.
 *
 * As PdfDocument.ToArray with PdfSaveOptions.Encryption = PdfEncryption.Aes256 in .NET: the
 * standard security handler, revision 6. The file key is random, so two saves give other bytes. To
 * remove the encryption, use awz_document_save_decrypted.
 *
 * @param document The document; it stays open and does not change.
 * @param options The passwords and the permissions. The library reads them during the call only,
 *    and clears its copies of the passwords when the call ends.
 * @param out_pdf Receives the encrypted PDF bytes. Free them with awz_free.
 * @param out_length Receives the number of bytes.
 * @return AWZ_OK; AWZ_ERROR_INVALID_ARGUMENT when options is NULL, the owner password equals a
 *    non-empty user password, attachments_only has no user password, or permissions or set holds a
 *    bit the library does not know; AWZ_ERROR_ENCRYPTION when the document is encrypted and was not
 *    opened with the owner password.
 */
AWZ_API awz_status AWZ_CALL awz_document_save_encrypted(awz_document* document, const awz_encryption_options* options, uint8_t** out_pdf, size_t* out_length);

/**
 * Saves the document to memory with a new AES-256 encryption for certificate holders.
 *
 * As PdfDocument.ToArray with PdfSaveOptions.Encryption = PdfEncryption.PublicKey and a
 * PdfRecipient per entry in .NET: the public-key security handler with AES-256. Each recipient
 * opens the file with the private key of its certificate, for example with awz_open_options.pkcs12,
 * and gets its own permissions. An RSA key gets key transport; an EC key gets key agreement (ECDH
 * with the AES key wrap). The file key is random, so two saves give other bytes. To remove the
 * encryption, use awz_document_save_decrypted.
 *
 * @param document The document; it stays open and does not change.
 * @param options The recipients, with the certificate and the permissions of each, and the key
 *    transport. The library reads them during the call only.
 * @param out_pdf Receives the encrypted PDF bytes. Free them with awz_free.
 * @param out_length Receives the number of bytes.
 * @return AWZ_OK; AWZ_ERROR_INVALID_ARGUMENT when options is NULL, there is no recipient or more
 *    than 1024, an entry has no certificate, or key_transport, set or permissions holds a value the
 *    library does not know; AWZ_ERROR_DATA when a certificate cannot be read or has neither an RSA
 *    nor an EC public key; AWZ_ERROR_ENCRYPTION when the document is encrypted and was not opened
 *    with the owner password.
 */
AWZ_API awz_status AWZ_CALL awz_document_save_encrypted_for_recipients(awz_document* document, const awz_recipient_encryption_options* options, uint8_t** out_pdf, size_t* out_length);

/**
 * Saves the document to memory without encryption.
 *
 * As PdfDocument.ToArray with PdfSaveOptions.Encryption = PdfEncryption.None in .NET. A document
 * without encryption gives the bytes of awz_document_save.
 *
 * @param document The document; it stays open and does not change.
 * @param out_pdf Receives the PDF bytes. Free them with awz_free.
 * @param out_length Receives the number of bytes.
 * @return AWZ_OK; AWZ_ERROR_ENCRYPTION when the document is encrypted and was not opened with the
 *    owner password.
 */
AWZ_API awz_status AWZ_CALL awz_document_save_decrypted(awz_document* document, uint8_t** out_pdf, size_t* out_length);

/**
 * Signs the document with a PAdES signature and returns the signed file.
 *
 * As PdfDocument.SignAsync with a CertificateSigner in .NET. The library saves changes made through
 * this interface as an incremental update, then appends the signature as another one, so signatures
 * already in the file stay valid. With an RSA key and a fixed signing_time, the same calls give the
 * same bytes. To check the result, open it and call awz_document_signatures. An encrypted document
 * is signed with the key it was opened with (awz_document_open_with_options): the update is written
 * with the file's own encryption, so the signed file opens with the same password or certificate.
 * The library keeps the file key, not the password, for the life of the handle. The encryption uses
 * random values, so the same calls give the same bytes for files without encryption only. From B-T
 * up, the call waits for the time-stamping service and, for B-LT and B-LTA, the revocation
 * services. Each request may take up to 60 seconds, and other calls on the same document wait until
 * the signing ends.
 *
 * @param document The document; it stays open and does not change.
 * @param options The key, the field and what the signature shows. The library reads the key during
 *    the call only. It clears its copies of the key password and of a key file, and frees the
 *    certificate and every key object when the call ends.
 * @param out_pdf Receives the signed PDF bytes. Free them with awz_free.
 * @param out_length Receives the number of bytes.
 * @return AWZ_OK; AWZ_ERROR_INVALID_ARGUMENT when options is NULL, no key or two keys are given, a
 *    field is out of range, or a level above AWZ_PADES_BASELINE_B has no timestamp_url;
 *    AWZ_ERROR_DATA when the key or a certificate cannot be read, for example with a wrong
 *    password, or the key has no RSA or ECDSA private key; AWZ_ERROR_IO when pkcs12_path cannot be
 *    read; AWZ_ERROR_SIGNATURE when the field is signed already, a certification signature or a
 *    lock forbids more signatures, or the time-stamping service fails; AWZ_ERROR_ENCRYPTION when
 *    the document is encrypted and was opened locked, or was opened with a user password whose
 *    permissions allow neither filling in forms nor adding annotations (a new signature field needs
 *    adding annotations).
 */
AWZ_API awz_status AWZ_CALL awz_document_sign(awz_document* document, const awz_signature_options* options, uint8_t** out_pdf, size_t* out_length);

/**
 * Checks every signature of the document and returns the report as JSON.
 *
 * As PdfSignatureValidator.Validate in .NET. integrity is valid, modified, invalid_signature,
 * certificate_mismatch, malformed or unsupported; trust is trusted, untrusted or not_checked;
 * revocation is no_data, good, revoked or unknown; level is B-B, B-T, B-LT, B-LTA or null;
 * modifications is none, validation_data, form_filling_and_signing, annotations or other. valid is
 * true when the signature holds: valid integrity, allowed changes after it, a chain that is not
 * untrusted and a certificate that is not revoked. weak_algorithms lists the weak algorithms the
 * signature uses; qualified_certificate is true for a qualified certificate (ETSI EN 319 412-5);
 * conforms_to_workflow and workflow_problems report the signing order and field lock, and do not
 * affect valid. The top-level diagnostics list holds file-level notes, such as a Limit entry when
 * the check stopped at its work limit. A document without signatures gives all_valid false and an
 * empty list. The signatures of an encrypted document opened with its password or certificate are
 * checked with that key; a document opened locked gives unsupported and an Encrypted diagnostic,
 * with an empty field name and no signer name, signing time, reason or location, because its
 * strings were never decrypted. Changes made through this interface are not part of the check: save
 * and open the file to check them.
 *
 * @param document The document. The library checks the bytes it was opened from, with the key it
 *    was opened with when the file is encrypted.
 * @param options The roots to trust and the time to check at; NULL checks the chains against the
 *    system's roots, now.
 * @param out_json Receives a JSON object, NUL-terminated UTF-8:
 *    {"all_valid":true,"signatures":[...],"diagnostics":[...]}. Each signature has field, kind
 *    (approval, certification or timestamp), sub_filter, signer_name, certificate_subject,
 *    certificate_sha256, signing_time and timestamp_time (in UTC, such as 2026-11-03T09:00:00Z),
 *    reason, location, docmdp_level, integrity, timestamp_valid, trust, trust_problems, revocation,
 *    level, covers_whole_document, modifications, modifications_permitted, weak_algorithms,
 *    qualified_certificate, conforms_to_workflow, workflow_problems and valid. Free it with
 *    awz_free.
 * @param out_length Receives the length in bytes, without the NUL; may be NULL.
 * @return AWZ_OK, also when a signature fails; AWZ_ERROR_DATA when trusted_roots cannot be read;
 *    AWZ_ERROR_INVALID_ARGUMENT when validation_time is not a time.
 */
AWZ_API awz_status AWZ_CALL awz_document_signatures(awz_document* document, const awz_verify_options* options, char** out_json, size_t* out_length);

/**
 * Starts a signing batch: many files signed with one call of your own signer.
 *
 * As PdfSigner.SignBatchAsync with an IBatchSigner in .NET. The steps: add each file with
 * awz_signing_batch_add, call awz_signing_batch_prepare, read each hash with
 * awz_signing_batch_hash, sign all hashes with one call of your signer (one PIN entry, or one
 * approval at a remote signing service), give each value with awz_signing_batch_set_signature, call
 * awz_signing_batch_finish, and read each signed file with awz_signing_batch_result. Batch signing
 * needs a licence that enables signature workflows at every level; this call checks it, so your
 * signer never receives a hash without it. An encrypted file that needs a password cannot join a
 * batch; sign it with awz_document_sign.
 *
 * @param options What and how to sign, as for awz_document_sign; it applies to every file. Give the
 *    signer's certificate (certificate, PEM or DER) and its chain, but no key: leave pkcs12,
 *    pkcs12_path, private_key and password unset. The library reads the options during this call
 *    only.
 * @param signer The hash algorithm and the RSA padding of your signer; NULL gives SHA-256, and PKCS
 *    #1 v1.5 for an RSA key.
 * @param out_batch Receives the batch. Free it with awz_signing_batch_free.
 * @return AWZ_OK; AWZ_ERROR_LICENSE when the licence does not enable signature workflows, before
 *    anything else is read; AWZ_ERROR_INVALID_ARGUMENT when options is NULL, gives a key or no
 *    certificate, or a field is out of range; AWZ_ERROR_DATA when a certificate cannot be read or
 *    has neither an RSA nor an ECDSA key.
 */
AWZ_API awz_status AWZ_CALL awz_signing_batch_new(const awz_signature_options* options, const awz_external_signer* signer, awz_signing_batch** out_batch);

/**
 * Adds a file to a signing batch.
 *
 * The files keep the order they are added in: the hashes and the signed files use the same index,
 * from 0. The file is read in awz_signing_batch_prepare.
 *
 * @param batch The batch, before awz_signing_batch_prepare.
 * @param data The file's bytes. The library copies them, so the caller may free them as soon as the
 *    call returns.
 * @param length The number of bytes.
 * @return AWZ_OK; AWZ_ERROR_INVALID_ARGUMENT when data is NULL or the batch is prepared already;
 *    AWZ_ERROR_INVALID_HANDLE.
 */
AWZ_API awz_status AWZ_CALL awz_signing_batch_add(awz_signing_batch* batch, const uint8_t* data, size_t length);

/**
 * Prepares every file of a signing batch and computes the hashes for your signer.
 *
 * When one file cannot be signed, no hash is handed out for any file, and the batch can only be
 * freed. Every prepared file stays in memory until the batch is freed: split thousands of large
 * files into smaller batches.
 *
 * @param batch The batch.
 * @param out_count Receives the number of files, which is the number of hashes; may be NULL.
 * @return AWZ_OK; AWZ_ERROR_INVALID_ARGUMENT when the batch holds no file or is prepared already;
 *    AWZ_ERROR_PDF when a file is not a readable PDF file; AWZ_ERROR_SIGNATURE when a file cannot
 *    take the signature (as for awz_document_sign); AWZ_ERROR_ENCRYPTION when a file is encrypted
 *    and cannot be signed without its password; AWZ_ERROR_LICENSE when the licence ended since
 *    awz_signing_batch_new.
 */
AWZ_API awz_status AWZ_CALL awz_signing_batch_prepare(awz_signing_batch* batch, size_t* out_count);

/**
 * Returns the hash of one file of a prepared signing batch, for your signer.
 *
 * Sign the hash as it is, without hashing it again: PKCS #1 v1.5 or RSASSA-PSS for an RSA key, as
 * awz_external_signer says, or ECDSA with a DER-encoded Ecdsa-Sig-Value for an EC key.
 *
 * @param batch The batch, after awz_signing_batch_prepare and before awz_signing_batch_finish.
 * @param index The zero-based index of the file, in the order the files were added.
 * @param out_hash Receives the hash of the DER-encoded signed attributes, made with the hash
 *    algorithm of the batch. Free it with awz_free.
 * @param out_length Receives the number of bytes: 32 for SHA-256, 48 for SHA-384, 64 for SHA-512.
 * @return AWZ_OK; AWZ_ERROR_INVALID_ARGUMENT when index is not a file of the batch, or the batch is
 *    not prepared or finished already; AWZ_ERROR_INVALID_HANDLE.
 */
AWZ_API awz_status AWZ_CALL awz_signing_batch_hash(awz_signing_batch* batch, size_t index, uint8_t** out_hash, size_t* out_length);

/**
 * Gives the signature value of one file of a prepared signing batch.
 *
 * Setting a value again replaces it. The library does not check the value: a wrong value gives a
 * signature whose integrity is invalid_signature.
 *
 * @param batch The batch, after awz_signing_batch_prepare and before awz_signing_batch_finish.
 * @param index The zero-based index of the file.
 * @param value The signature value your signer made from the hash of this file. The library copies
 *    it.
 * @param length The number of bytes.
 * @return AWZ_OK; AWZ_ERROR_INVALID_ARGUMENT when value is NULL or empty, index is not a file of
 *    the batch, or the batch is not prepared or finished already; AWZ_ERROR_INVALID_HANDLE.
 */
AWZ_API awz_status AWZ_CALL awz_signing_batch_set_signature(awz_signing_batch* batch, size_t index, const uint8_t* value, size_t length);

/**
 * Writes the signature values into the files of a signing batch and runs the steps after the
 * signer.
 *
 * From PAdES B-T on, each file gets its time-stamp here, and from B-LT on its validation data.
 * After this call, read the signed files with awz_signing_batch_result.
 *
 * @param batch The batch, with a signature value for every file.
 * @return AWZ_OK; AWZ_ERROR_INVALID_ARGUMENT when a file has no signature value yet (the batch
 *    stays prepared), or the batch is not prepared or finished already; AWZ_ERROR_SIGNATURE when
 *    the time-stamping service or a revocation service fails.
 */
AWZ_API awz_status AWZ_CALL awz_signing_batch_finish(awz_signing_batch* batch);

/**
 * Returns one signed file of a finished signing batch.
 *
 * @param batch The batch, after awz_signing_batch_finish.
 * @param index The zero-based index of the file, in the order the files were added.
 * @param out_pdf Receives the signed PDF bytes: the file followed by one incremental update per
 *    PAdES step. Free them with awz_free.
 * @param out_length Receives the number of bytes.
 * @return AWZ_OK; AWZ_ERROR_INVALID_ARGUMENT when index is not a file of the batch, or the batch is
 *    not finished; AWZ_ERROR_INVALID_HANDLE.
 */
AWZ_API awz_status AWZ_CALL awz_signing_batch_result(awz_signing_batch* batch, size_t index, uint8_t** out_pdf, size_t* out_length);

/**
 * Frees a signing batch, also one that did not finish.
 *
 * Freeing a handle twice, or a handle of another kind, is reported through awz_last_error_message
 * and otherwise ignored. A valid or NULL handle leaves the last error as it is.
 *
 * @param batch The batch, or NULL (then nothing happens).
 */
AWZ_API void AWZ_CALL awz_signing_batch_free(awz_signing_batch* batch);

/**
 * Places the pages of a document onto new sheets: several pages per sheet (n-up), a booklet, or
 * each page scaled to a paper size.
 *
 * As PdfImpose.NUp, PdfImpose.Booklet and PdfImpose.Scale in .NET. The new file is saved at once;
 * open it with awz_document_open to change it further. The same options give the same bytes as
 * impose() of the tools add-on in the browser package.
 *
 * @param document The document; it is not changed.
 * @param options_json The options as a JSON object, UTF-8; NULL for the defaults (two pages per
 *    sheet). layout is "n-up" (the default), "booklet" or "scale". n-up takes pagesPerSheet,
 *    columns, rows, sheet, keepSheetOrientation, margin, gap, order ("horizontal", "vertical",
 *    "horizontal-rtl") and drawFrames. booklet takes sheet, margin and binding ("left", "right").
 *    scale takes size (required), mode ("contain", "cover", "stretch"), matchOrientation and
 *    margin. A size is a name ("A3", "A4", "A5", "letter", "legal") or {"width":…,"height":…} in
 *    points. save holds the save options of the new file. It is the JSON of impose() in the browser
 *    package.
 * @param out_pdf Receives the new PDF file. Free it with awz_free.
 * @param out_length Receives the number of bytes.
 * @return AWZ_OK; AWZ_ERROR_DATA when the options are not valid JSON; AWZ_ERROR_INVALID_ARGUMENT
 *    when the options are not a JSON object, or an option is not valid or has the wrong JSON type
 *    (such as a number for layout or text for a true-or-false option; a wrong type is never read as
 *    not set); AWZ_ERROR_ENCRYPTION when the document was opened locked (encrypted, without its
 *    key).
 */
AWZ_API awz_status AWZ_CALL awz_document_impose(awz_document* document, const char* options_json, uint8_t** out_pdf, size_t* out_length);

/**
 * Compares the text of two versions of a document, word by word, and on request makes a report
 * file.
 *
 * As PdfCompare.CompareText and PdfCompare.CreateReport in .NET. The same documents and options
 * give the same JSON as compare() of the tools add-on in the browser package.
 *
 * @param before The old version; it is not changed.
 * @param after The new version; it is not changed. It may be before itself.
 * @param options_json The options as a JSON object, UTF-8; NULL for the defaults:
 *    {"ignoreCase":false,"ignorePunctuation":false,"maxEdits":4000}, with maxEdits from 0 to 8000.
 *    save holds the save options of the report file. It is the JSON of compare() in the browser
 *    package; its report key is not read here, because out_report asks for the report.
 * @param out_json Receives the diff as JSON, NUL-terminated UTF-8: an object with equal,
 *    wordsBefore, wordsAfter and changes. Each change has kind ("inserted", "deleted" or
 *    "replaced"), before, after, pageBefore and pageAfter (zero-based), and boundsBefore and
 *    boundsAfter: lists of {"x":…,"y":…,"width":…,"height":…} in points. Free it with awz_free.
 * @param out_length Receives the length of the JSON in bytes, without the NUL; may be NULL.
 * @param out_report Receives the report file: a summary page, then both versions side by side with
 *    the changes highlighted. Free it with awz_free. NULL makes no report, which is faster.
 * @param out_report_length Receives the number of bytes of the report; may be NULL.
 * @return AWZ_OK, also when the texts differ; AWZ_ERROR_DATA when the options are not valid JSON;
 *    AWZ_ERROR_INVALID_ARGUMENT when the options are not a JSON object, or an option is not valid
 *    or has the wrong JSON type (such as a number for layout or text for a true-or-false option; a
 *    wrong type is never read as not set); AWZ_ERROR_ENCRYPTION when a document was opened locked
 *    (encrypted, without its key).
 */
AWZ_API awz_status AWZ_CALL awz_document_compare_text(awz_document* before, awz_document* after, const char* options_json, char** out_json, size_t* out_length, uint8_t** out_report, size_t* out_report_length);

/**
 * Makes a document smaller with the steps of a preset, each with a switch of its own, and reports
 * what each step did.
 *
 * As PdfOptimize.Optimize with PdfOptimizeOptions in .NET; the same options give the same bytes. An
 * encrypted document opened with its password keeps its encryption and permissions. A step that the
 * conformance of the file does not allow is skipped, and the report gives the reason.
 *
 * @param document The document; it is not changed.
 * @param options The preset, the steps switched on or off and the values of the image steps; NULL
 *    for the default preset.
 * @param out_pdf Receives the optimized file; the original when no smaller file came out. Free it
 *    with awz_free.
 * @param out_length Receives the number of bytes.
 * @param out_report Receives the report as JSON, NUL-terminated UTF-8: an object with size,
 *    originalSize, keptOriginal, bytesSaved (each step that ran, by name, with the bytes it saved),
 *    skippedSteps (a list of {"step":…,"reason":…} for each step that was on but did not run),
 *    imagesCropped, imagesResampled, imagesReencoded, fontsMerged, duplicatesRemoved and
 *    streamsRecompressed. The step names are removeUnusedObjects, objectStreams, recompressStreams,
 *    removeDuplicates, mergeFontSubsets, removeThumbnails, cropImages, resampleImages, jpegImages
 *    and removeMetadata. It is the JSON of optimize() in the browser package. Free it with
 *    awz_free. May be NULL.
 * @param out_report_length Receives the length of the report in bytes, without the NUL; may be
 *    NULL.
 * @return AWZ_OK; AWZ_ERROR_INVALID_ARGUMENT when an option is not valid (a preset or step that
 *    does not exist, a step both on and off, a resolution below 0 or not finite, a JPEG quality
 *    above 100) or the file is signed, because a new save would make its signatures invalid;
 *    AWZ_ERROR_ENCRYPTION when the document was opened locked (encrypted, without its key).
 */
AWZ_API awz_status AWZ_CALL awz_document_optimize_with(awz_document* document, const awz_optimize_options* options, uint8_t** out_pdf, size_t* out_length, char** out_report, size_t* out_report_length);

/**
 * Creates an empty document.
 *
 * The document owns every page and element made from it. Calls on one document wait for each other,
 * so give each thread its own document for parallel work.
 *
 * @param out_builder Receives the document. Free it with awz_builder_free.
 * @return AWZ_OK.
 */
AWZ_API awz_status AWZ_CALL awz_builder_new(awz_builder** out_builder);

/**
 * Frees a document with all its pages and elements.
 *
 * Every awz_page and awz_elem handle of the document stops working. Freeing a handle twice, or a
 * handle of another kind, is reported through awz_last_error_message and otherwise ignored. A valid
 * or NULL handle leaves the last error as it is.
 *
 * @param builder The document, or NULL (then nothing happens).
 */
AWZ_API void AWZ_CALL awz_builder_free(awz_builder* builder);

/**
 * Sets the document information shown by viewers and search engines.
 *
 * @param builder The document.
 * @param info The information. Set its size field to sizeof(awz_builder_info).
 * @return AWZ_OK or AWZ_ERROR_INVALID_ARGUMENT.
 */
AWZ_API awz_status AWZ_CALL awz_builder_set_info(awz_builder* builder, const awz_builder_info* info);

/**
 * Sets the text style that all text starts from.
 *
 * @param builder The document.
 * @param style The style, or NULL to remove it. Its font can be a registered family or a standard
 *    font. It takes no alignment or spacing.
 * @return AWZ_OK or AWZ_ERROR_INVALID_ARGUMENT.
 */
AWZ_API awz_status AWZ_CALL awz_builder_set_base_style(awz_builder* builder, const awz_text_style* style);

/**
 * Registers a font from memory, for awz_text_set_font.
 *
 * Register the bold and italic faces under the same family name. The document embeds a subset of
 * each face it uses. Any text, heading, table cell or base style can name the family. A character
 * the font of a text does not have comes from the first other registered family that has it, in the
 * order of registration.
 *
 * @param builder The document.
 * @param family The family name to use it under, NUL-terminated UTF-8.
 * @param data The TrueType or OpenType file. The library copies it.
 * @param length The number of bytes.
 * @param options Which face of the family this is; NULL for the regular face.
 * @return AWZ_OK; AWZ_ERROR_DATA when the bytes are not a font the library can embed;
 *    AWZ_ERROR_INVALID_ARGUMENT when the family already has this face, the name contains a comma,
 *    or the name belongs to a standard font (Helvetica, Times, Courier and their other names, such
 *    as Arial or serif).
 */
AWZ_API awz_status AWZ_CALL awz_builder_register_font(awz_builder* builder, const char* family, const uint8_t* data, size_t length, const awz_font_options* options);

/**
 * Registers a font from a file, for awz_text_set_font.
 *
 * @param builder The document.
 * @param family The family name to use it under, NUL-terminated UTF-8.
 * @param path The path of the TrueType or OpenType file, NUL-terminated UTF-8.
 * @param options Which face of the family this is; NULL for the regular face.
 * @return AWZ_OK; AWZ_ERROR_IO when the file cannot be read; otherwise as
 *    awz_builder_register_font.
 */
AWZ_API awz_status AWZ_CALL awz_builder_register_font_file(awz_builder* builder, const char* family, const char* path, const awz_font_options* options);

/**
 * Adds a run of pages.
 *
 * The run starts on a new page. Content that does not fit continues on more pages with the same
 * size, margins, header and footer.
 *
 * @param builder The document.
 * @param size The standard page size. Width and height in the options replace it.
 * @param options A custom size, the orientation and the margins; NULL for none. A refused option
 *    adds no page.
 * @param out_page Receives the page; may be NULL. The document owns it.
 * @return AWZ_OK or AWZ_ERROR_INVALID_ARGUMENT.
 */
AWZ_API awz_status AWZ_CALL awz_builder_add_page(awz_builder* builder, awz_page_size size, const awz_page_options* options, awz_page** out_page);

/**
 * Lays the document out and returns the number of pages.
 *
 * The builder keeps the layout until the next change, so a following awz_builder_save does not lay
 * the document out again.
 *
 * @param builder The document.
 * @param out_count Receives the number of pages.
 * @return AWZ_OK, or the errors of awz_builder_save.
 */
AWZ_API awz_status AWZ_CALL awz_builder_page_count(awz_builder* builder, int32_t* out_count);

/**
 * Lays the document out and returns the PDF file.
 *
 * The document stays open: change it and save it again. The same calls always give the same bytes.
 * The builder keeps the layout until the next change, so saving again without a change does not lay
 * the document out again.
 *
 * @param builder The document.
 * @param out_pdf Receives the PDF bytes. Free them with awz_free.
 * @param out_length Receives the number of bytes.
 * @return AWZ_OK; AWZ_ERROR_LAYOUT when content does not fit or cannot go where it is, or rows and
 *    tables with auto tracks nest more than 10 levels deep around text with page numbers;
 *    AWZ_ERROR_INVALID_ARGUMENT when the document has no pages, or a table has fewer rows than its
 *    head and foot rows; AWZ_ERROR_DATA when text in a registered font has a character that no
 *    registered font has a glyph for; AWZ_ERROR_UNSUPPORTED when text in a registered font is in a
 *    script that needs the HarfBuzz shaper and the managed shaper is in use;
 *    AWZ_ERROR_OUT_OF_MEMORY when the thread stack is too small for the nesting.
 */
AWZ_API awz_status AWZ_CALL awz_builder_save(awz_builder* builder, uint8_t** out_pdf, size_t* out_length);

/**
 * Lays the document out and writes the PDF file.
 *
 * @param builder The document.
 * @param path The path, NUL-terminated UTF-8. An existing file is replaced.
 * @return AWZ_OK; AWZ_ERROR_IO when the file cannot be written; otherwise as awz_builder_save.
 */
AWZ_API awz_status AWZ_CALL awz_builder_save_file(awz_builder* builder, const char* path);

/**
 * Lays the document out and opens the result, to add form fields or to read it.
 *
 * @param builder The document; it stays open and can be changed further.
 * @param out_document Receives the open document, which does not depend on builder. Free it with
 *    awz_document_free.
 * @return AWZ_OK, or the errors of awz_builder_save.
 */
AWZ_API awz_status AWZ_CALL awz_builder_to_document(awz_builder* builder, awz_document** out_document);

/**
 * Sets the size of a page in points.
 *
 * @param page The page.
 * @param width The width in points, up to 14400.
 * @param height The height in points, up to 14400.
 * @return AWZ_OK or AWZ_ERROR_INVALID_ARGUMENT.
 */
AWZ_API awz_status AWZ_CALL awz_page_set_size(awz_page* page, double width, double height);

/**
 * Turns a page on its long side, or back.
 *
 * @param page The page.
 * @param landscape Non-zero for landscape.
 * @return AWZ_OK.
 */
AWZ_API awz_status AWZ_CALL awz_page_set_landscape(awz_page* page, int32_t landscape);

/**
 * Sets the margins of a page.
 *
 * The header and footer sit inside the top and bottom margins, so leave room for them.
 *
 * @param page The page.
 * @param top The top margin in points.
 * @param right The right margin in points.
 * @param bottom The bottom margin in points.
 * @param left The left margin in points.
 * @return AWZ_OK or AWZ_ERROR_INVALID_ARGUMENT.
 */
AWZ_API awz_status AWZ_CALL awz_page_set_margins(awz_page* page, double top, double right, double bottom, double left);

/**
 * Returns the column that holds the content of a page.
 *
 * @param page The page.
 * @param out_column Receives the column.
 * @return AWZ_OK.
 */
AWZ_API awz_status AWZ_CALL awz_page_content(awz_page* page, awz_elem** out_column);

/**
 * Returns the column that repeats at the top of every page of a page run.
 *
 * @param page The page.
 * @param out_column Receives the column.
 * @return AWZ_OK.
 */
AWZ_API awz_status AWZ_CALL awz_page_header(awz_page* page, awz_elem** out_column);

/**
 * Returns the column that repeats at the bottom of every page of a page run.
 *
 * Page numbers go here: awz_text_append_page_number and awz_text_append_page_count.
 *
 * @param page The page.
 * @param out_column Receives the column.
 * @return AWZ_OK.
 */
AWZ_API awz_status AWZ_CALL awz_page_footer(awz_page* page, awz_elem** out_column);

/**
 * Sets the horizontal alignment of a column, text, heading, image or SVG drawing.
 *
 * @param elem The element.
 * @param align The alignment. A column passes it on to its children; AWZ_ALIGN_DEFAULT takes it
 *    from the parent again.
 * @return AWZ_OK; AWZ_ERROR_INVALID_ARGUMENT for an element without an alignment (a row, table,
 *    list, space or page break).
 */
AWZ_API awz_status AWZ_CALL awz_elem_set_align(awz_elem* elem, awz_align align);

/**
 * Sets the left and right margins of a column, row, text, heading, image, SVG drawing, table or
 * list: the element is indented from the edges of the column around it and gets narrower. Margins
 * of nested elements add up. A negative margin pulls the element out, but never past the edge of
 * the column.
 *
 * Every call replaces both margins. The first-line indent and the markers of a list are measured
 * from the indented edge. The margins change the layout only, not the document structure.
 *
 * @param elem The element.
 * @param left The left margin in points, from -1000000 to 1000000; 0 for none.
 * @param right The right margin in points, from -1000000 to 1000000; 0 for none.
 * @return AWZ_OK; AWZ_ERROR_INVALID_ARGUMENT for a margin that is not finite or too large, and for
 *    a space or page break, which have no box.
 */
AWZ_API awz_status AWZ_CALL awz_elem_set_margins(awz_elem* elem, double left, double right);

/**
 * Sets the padding of each side of a column with a box (awz_column_set_box), or of the column of a
 * table or row cell: the space between the edge and the content.
 *
 * It wins over the padding of awz_column_set_box and of the table. A later awz_column_set_box
 * replaces the whole box, these sides too.
 *
 * @param column The column.
 * @param top The padding above the content in points, from 0 to 1000000.
 * @param right The padding right of the content in points.
 * @param bottom The padding below the content in points.
 * @param left The padding left of the content in points.
 * @return AWZ_OK; AWZ_ERROR_INVALID_ARGUMENT for a padding that is negative, not finite or too
 *    large, and for a column that has no box and is no cell.
 */
AWZ_API awz_status AWZ_CALL awz_column_set_padding(awz_elem* column, double top, double right, double bottom, double left);

/**
 * Adds a nested column.
 *
 * @param column The parent column.
 * @param out_column Receives the new column; may be NULL.
 * @return AWZ_OK; AWZ_ERROR_INVALID_ARGUMENT when elements nest deeper than 64 levels.
 */
AWZ_API awz_status AWZ_CALL awz_column_add_column(awz_elem* column, awz_elem** out_column);

/**
 * Puts a column into a box: padding, fill, border and rounded corners.
 *
 * A box cannot be removed again.
 *
 * @param column The column.
 * @param options The box. Every call replaces the whole box; a field that is not set gets the
 *    layout default, which is 0 for padding.
 * @return AWZ_OK or AWZ_ERROR_INVALID_ARGUMENT; AWZ_ERROR_LAYOUT when the column already holds a
 *    page break, because a box cannot break.
 */
AWZ_API awz_status AWZ_CALL awz_column_set_box(awz_elem* column, const awz_box_options* options);

/**
 * Keeps a column on one page: when it does not fit, it moves to the next page as a whole.
 *
 * @param column The column.
 * @param keep Non-zero to keep it together.
 * @return AWZ_OK; AWZ_ERROR_LAYOUT when keep is non-zero and the column already holds a page break.
 */
AWZ_API awz_status AWZ_CALL awz_column_set_keep_together(awz_elem* column, int32_t keep);

/**
 * Adds a row: columns side by side.
 *
 * @param column The parent column.
 * @param options The tracks and the gap; NULL for none. A refused option, such as a track list that
 *    is not valid, adds no row.
 * @param out_row Receives the row; may be NULL, but then cells cannot be added.
 * @return AWZ_OK or AWZ_ERROR_INVALID_ARGUMENT.
 */
AWZ_API awz_status AWZ_CALL awz_column_add_row(awz_elem* column, const awz_row_options* options, awz_elem** out_row);

/**
 * Sets the widths of the cells of a row.
 *
 * @param row The row.
 * @param tracks The widths, separated by spaces: 120 points, 30%, 2fr for a share of the rest, auto
 *    for the content. Without it the cells share the width equally.
 * @return AWZ_OK; AWZ_ERROR_INVALID_ARGUMENT when the list is not valid, and then the row keeps its
 *    widths. Auto tracks nested more than 10 levels deep around text with page numbers still fail
 *    at awz_builder_save.
 */
AWZ_API awz_status AWZ_CALL awz_row_set_tracks(awz_elem* row, const char* tracks);

/**
 * Sets the gap between the cells of a row.
 *
 * @param row The row.
 * @param gap The gap in points.
 * @return AWZ_OK or AWZ_ERROR_INVALID_ARGUMENT.
 */
AWZ_API awz_status AWZ_CALL awz_row_set_gap(awz_elem* row, double gap);

/**
 * Adds a cell to a row and returns its column.
 *
 * @param row The row.
 * @param options The cell's options; NULL for the defaults. The cell holds a column, so bold,
 *    font_size and color are refused.
 * @param out_column Receives the column of the cell; may be NULL.
 * @return AWZ_OK or AWZ_ERROR_INVALID_ARGUMENT.
 */
AWZ_API awz_status AWZ_CALL awz_row_add_column(awz_elem* row, const awz_cell_options* options, awz_elem** out_column);

/**
 * Sets the width of the column of the cell added last to a row, as awz_table_set_cell_width does in
 * a table. It applies to an auto or fr track and to a row without tracks; the widest width of a
 * column counts, and a cell that spans several columns does not set one.
 *
 * @param row The row.
 * @param width The width in points, from 0 to 1000000; 0 for none.
 * @return AWZ_OK; AWZ_ERROR_INVALID_ARGUMENT for a width that is negative, not finite or too large,
 *    and when the row has no cell yet.
 */
AWZ_API awz_status AWZ_CALL awz_row_set_cell_width(awz_elem* row, double width);

/**
 * Adds a paragraph.
 *
 * Characters outside Windows-1252 show as a question mark in Helvetica, Times and Courier. Register
 * a font for other scripts.
 *
 * @param column The parent column.
 * @param text The text, NUL-terminated UTF-8. A line feed starts a new line.
 * @param style The style of the whole paragraph; NULL for none. A refused style adds no paragraph.
 * @param out_text Receives the text element, to style it; may be NULL.
 * @return AWZ_OK or AWZ_ERROR_INVALID_ARGUMENT.
 */
AWZ_API awz_status AWZ_CALL awz_column_add_text(awz_elem* column, const char* text, const awz_text_style* style, awz_elem** out_text);

/**
 * Adds a heading. It becomes a bookmark and a heading in the document structure.
 *
 * @param column The parent column.
 * @param level The level, 1 to 6.
 * @param text The text, NUL-terminated UTF-8.
 * @param style The style, on top of the look of the level; NULL for none. A refused style adds no
 *    heading.
 * @param out_heading Receives the heading; may be NULL. The awz_text_set_* functions and
 *    awz_elem_set_align work on it.
 * @return AWZ_OK or AWZ_ERROR_INVALID_ARGUMENT.
 */
AWZ_API awz_status AWZ_CALL awz_column_add_heading(awz_elem* column, int32_t level, const char* text, const awz_text_style* style, awz_elem** out_heading);

/**
 * Adds empty vertical space.
 *
 * @param column The parent column.
 * @param height The height in points.
 * @return AWZ_OK or AWZ_ERROR_INVALID_ARGUMENT.
 */
AWZ_API awz_status AWZ_CALL awz_column_add_space(awz_elem* column, double height);

/**
 * Continues the page run on a new page.
 *
 * @param column The parent column: the content of a page, a column inside it, or the column of a
 *    list item there. A header, a footer, a cell of a row or table, a column with a box and a
 *    column that stays on one page cannot break, and nor can a column inside one of them.
 * @return AWZ_OK; AWZ_ERROR_LAYOUT when the column cannot break, and then nothing is added.
 */
AWZ_API awz_status AWZ_CALL awz_column_add_page_break(awz_elem* column);

/**
 * Continues the page run on a new page on the given side: a right-hand (odd) or a left-hand (even)
 * page. When the next page would be on the other side, a blank page goes in before it. Like
 * awz_column_add_page_break, a break at the top of an empty page adds no page, unless that page is
 * on the wrong side.
 *
 * @param column The parent column: the content of a page, a column inside it, or the column of a
 *    list item there. A header, a footer, a cell of a row or table, a column with a box and a
 *    column that stays on one page cannot break, and nor can a column inside one of them.
 * @param side The side. AWZ_BREAK_TO_NEXT is the same as awz_column_add_page_break.
 * @param suppress_master_content Non-zero to leave the header and footer off a blank page that goes
 *    in.
 * @return AWZ_OK; AWZ_ERROR_INVALID_ARGUMENT for an unknown side; AWZ_ERROR_LAYOUT when the column
 *    cannot break, and then nothing is added.
 */
AWZ_API awz_status AWZ_CALL awz_column_add_page_break_to(awz_elem* column, awz_break_to side, int32_t suppress_master_content);

/**
 * Adds a blank page on purpose. It always adds a page, also at the top of a page that is still
 * empty, where awz_column_add_page_break adds none. Content after it continues on the next page. A
 * document may hold at most 10,000 blank pages.
 *
 * @param column The parent column: the content of a page, a column inside it, or the column of a
 *    list item there. A header, a footer, a cell of a row or table, a column with a box and a
 *    column that stays on one page cannot break, and nor can a column inside one of them.
 * @param suppress_master_content Non-zero to leave the header and footer off the blank page, so it
 *    stays truly empty.
 * @return AWZ_OK; AWZ_ERROR_LAYOUT when the column cannot break, and then nothing is added.
 */
AWZ_API awz_status AWZ_CALL awz_column_add_blank_page(awz_elem* column, int32_t suppress_master_content);

/**
 * Adds a raster image from memory: PNG, JPEG, GIF, TIFF or WebP.
 *
 * @param column The parent column.
 * @param data The image file. The library decodes it during the call.
 * @param length The number of bytes.
 * @param options The size, position and description; NULL for the image's own size.
 * @param out_image Receives the image element; may be NULL.
 * @return AWZ_OK; AWZ_ERROR_DATA when the bytes are not an image the library can read.
 */
AWZ_API awz_status AWZ_CALL awz_column_add_image(awz_elem* column, const uint8_t* data, size_t length, const awz_image_options* options, awz_elem** out_image);

/**
 * Adds a raster image from a file.
 *
 * @param column The parent column.
 * @param path The path, NUL-terminated UTF-8.
 * @param options The size, position and description; NULL for the image's own size.
 * @param out_image Receives the image element; may be NULL.
 * @return AWZ_OK; AWZ_ERROR_IO when the file cannot be read; AWZ_ERROR_DATA when it is not an image
 *    the library can read.
 */
AWZ_API awz_status AWZ_CALL awz_column_add_image_file(awz_elem* column, const char* path, const awz_image_options* options, awz_elem** out_image);

/**
 * Adds an SVG drawing as vector graphics.
 *
 * @param column The parent column.
 * @param markup The SVG markup, NUL-terminated UTF-8.
 * @param options The size, position and description; NULL for the drawing's own size.
 * @param out_svg Receives the SVG element; may be NULL.
 * @return AWZ_OK; AWZ_ERROR_DATA when the markup is not a drawing the library can read.
 */
AWZ_API awz_status AWZ_CALL awz_column_add_svg(awz_elem* column, const char* markup, const awz_image_options* options, awz_elem** out_svg);

/**
 * Adds a table.
 *
 * @param column The parent column.
 * @param columns The number of columns, 1 to 1000. They share the width equally until
 *    awz_table_set_tracks says otherwise.
 * @param options The tracks, lines, padding and spacing; NULL for none. A refused option adds no
 *    table.
 * @param out_table Receives the table; may be NULL, but then cells cannot be added.
 * @return AWZ_OK or AWZ_ERROR_INVALID_ARGUMENT.
 */
AWZ_API awz_status AWZ_CALL awz_column_add_table(awz_elem* column, int32_t columns, const awz_table_options* options, awz_elem** out_table);

/**
 * Adds a list.
 *
 * @param column The parent column.
 * @param style The kind of marker.
 * @param options The first number and the indent; NULL for the defaults. A refused option adds no
 *    list.
 * @param out_list Receives the list; may be NULL, but then items cannot be added.
 * @return AWZ_OK or AWZ_ERROR_INVALID_ARGUMENT.
 */
AWZ_API awz_status AWZ_CALL awz_column_add_list(awz_elem* column, awz_list_style style, const awz_list_options* options, awz_elem** out_list);

/**
 * Adds content that runs down several columns side by side and continues on the next page, as
 * IContent.Columns does in .NET. Paragraphs break between lines at the bottom of a column; boxes
 * and tables move to the next column.
 *
 * The rule needs rule_color; rule_style changes how it is drawn. A page break cannot go into the
 * columns.
 *
 * @param column The parent column.
 * @param count The number of columns, 1 to 12.
 * @param options The gap, the balance, the rule between the columns and its style; NULL for the
 *    defaults. A refused option adds no columns.
 * @param out_column Receives the column whose content runs down the columns; may be NULL, but then
 *    nothing can be added to it.
 * @return AWZ_OK or AWZ_ERROR_INVALID_ARGUMENT.
 */
AWZ_API awz_status AWZ_CALL awz_column_add_columns(awz_elem* column, int32_t count, const awz_columns_options* options, awz_elem** out_column);

/**
 * Changes the style of a whole paragraph or heading in one call.
 *
 * @param text The text or heading element.
 * @param style The style. Fields that are not set stay as they are.
 * @return AWZ_OK or AWZ_ERROR_INVALID_ARGUMENT. A refused style changes nothing.
 */
AWZ_API awz_status AWZ_CALL awz_text_set_style(awz_elem* text, const awz_text_style* style);

/**
 * Sets the font of a text or heading: Helvetica, Times, Courier or a family from
 * awz_builder_register_font.
 *
 * Text in a registered font takes every style a standard font takes: pieces with their own style,
 * page numbers, underline and strike. A character the face has no glyph for comes from the next
 * registered family that has it, in the order of registration. When no registered font has it,
 * awz_builder_save returns AWZ_ERROR_DATA.
 *
 * @param text The text or heading element.
 * @param family The family, NUL-terminated UTF-8.
 * @return AWZ_OK; AWZ_ERROR_INVALID_ARGUMENT for a family that is not known.
 */
AWZ_API awz_status AWZ_CALL awz_text_set_font(awz_elem* text, const char* family);

/**
 * Sets the font size of a text or heading.
 *
 * @param text The text or heading element.
 * @param points The size in points.
 * @return AWZ_OK or AWZ_ERROR_INVALID_ARGUMENT.
 */
AWZ_API awz_status AWZ_CALL awz_text_set_size(awz_elem* text, double points);

/**
 * Sets a text or heading in bold, or back.
 *
 * A registered family without a bold face shows the regular face.
 *
 * @param text The text or heading element.
 * @param bold Non-zero for bold.
 * @return AWZ_OK.
 */
AWZ_API awz_status AWZ_CALL awz_text_set_bold(awz_elem* text, int32_t bold);

/**
 * Sets a text or heading in italic, or back.
 *
 * @param text The text or heading element.
 * @param italic Non-zero for italic.
 * @return AWZ_OK.
 */
AWZ_API awz_status AWZ_CALL awz_text_set_italic(awz_elem* text, int32_t italic);

/**
 * Sets the colour of a text or heading.
 *
 * @param text The text or heading element.
 * @param color The colour as #RRGGBB.
 * @return AWZ_OK or AWZ_ERROR_INVALID_ARGUMENT.
 */
AWZ_API awz_status AWZ_CALL awz_text_set_color(awz_elem* text, const char* color);

/**
 * Sets the line height of a text or heading.
 *
 * @param text The text or heading element.
 * @param multiple The line height as a multiple of the font size.
 * @return AWZ_OK or AWZ_ERROR_INVALID_ARGUMENT.
 */
AWZ_API awz_status AWZ_CALL awz_text_set_line_height(awz_elem* text, double multiple);

/**
 * Sets the space above and below a text or heading.
 *
 * @param text The text or heading element.
 * @param before The space above in points.
 * @param after The space below in points.
 * @return AWZ_OK or AWZ_ERROR_INVALID_ARGUMENT.
 */
AWZ_API awz_status AWZ_CALL awz_text_set_spacing(awz_elem* text, double before, double after);

/**
 * Appends text to a paragraph, optionally with a style of its own.
 *
 * @param text The text element.
 * @param value The text to append, NUL-terminated UTF-8.
 * @param style The style of this piece; NULL to follow the paragraph. A set bit with a zero value
 *    switches a flag off for this piece. It takes no line height, alignment or spacing.
 * @return AWZ_OK or AWZ_ERROR_INVALID_ARGUMENT.
 */
AWZ_API awz_status AWZ_CALL awz_text_append(awz_elem* text, const char* value, const awz_text_style* style);

/**
 * Appends the number of the current page. Use it in a footer or header.
 *
 * @param text The text element.
 * @return AWZ_OK.
 */
AWZ_API awz_status AWZ_CALL awz_text_append_page_number(awz_elem* text);

/**
 * Appends the number of pages of the document.
 *
 * @param text The text element.
 * @return AWZ_OK.
 */
AWZ_API awz_status AWZ_CALL awz_text_append_page_count(awz_elem* text);

/**
 * Sets the widths of the columns of a table.
 *
 * @param table The table.
 * @param tracks The widths, separated by spaces: 120 points, 30%, 2fr for a share of the rest, auto
 *    for the content.
 * @return AWZ_OK; AWZ_ERROR_INVALID_ARGUMENT when the list is not valid, and then the table keeps
 *    its widths. Auto tracks nested more than 10 levels deep around text with page numbers still
 *    fail at awz_builder_save.
 */
AWZ_API awz_status AWZ_CALL awz_table_set_tracks(awz_elem* table, const char* tracks);

/**
 * Says how many rows at the start form the head, and how many at the end form the foot.
 *
 * @param table The table.
 * @param head The number of head rows. They repeat on every page the table runs over.
 * @param foot The number of foot rows.
 * @return AWZ_OK or AWZ_ERROR_INVALID_ARGUMENT.
 */
AWZ_API awz_status AWZ_CALL awz_table_set_head_foot(awz_elem* table, int32_t head, int32_t foot);

/**
 * Sets the alignment of a whole column of a table.
 *
 * @param table The table.
 * @param column The zero-based column.
 * @param align The alignment; AWZ_ALIGN_DEFAULT removes it.
 * @return AWZ_OK; AWZ_ERROR_INVALID_ARGUMENT also when the table has no such column.
 */
AWZ_API awz_status AWZ_CALL awz_table_set_column_align(awz_elem* table, int32_t column, awz_align align);

/**
 * Sets the lines of a table.
 *
 * @param table The table.
 * @param lines The lines: AWZ_LINES_* values combined with |.
 * @param color The colour as #RRGGBB; NULL for the default.
 * @param width The width in points; 0 for the default.
 * @return AWZ_OK or AWZ_ERROR_INVALID_ARGUMENT.
 */
AWZ_API awz_status AWZ_CALL awz_table_set_lines(awz_elem* table, int32_t lines, const char* color, double width);

/**
 * Sets the padding of the cells of a table.
 *
 * @param table The table.
 * @param horizontal The padding left and right in points.
 * @param vertical The padding above and below in points.
 * @return AWZ_OK or AWZ_ERROR_INVALID_ARGUMENT.
 */
AWZ_API awz_status AWZ_CALL awz_table_set_padding(awz_elem* table, double horizontal, double vertical);

/**
 * Fills every other body row with a colour.
 *
 * @param table The table.
 * @param color The colour as #RRGGBB.
 * @return AWZ_OK or AWZ_ERROR_INVALID_ARGUMENT.
 */
AWZ_API awz_status AWZ_CALL awz_table_set_zebra(awz_elem* table, const char* color);

/**
 * Sets the space above and below a table.
 *
 * @param table The table.
 * @param before The space above in points.
 * @param after The space below in points.
 * @return AWZ_OK or AWZ_ERROR_INVALID_ARGUMENT.
 */
AWZ_API awz_status AWZ_CALL awz_table_set_spacing(awz_elem* table, double before, double after);

/**
 * Adds a cell with text. Cells fill the rows from left to right; a full row starts the next one.
 *
 * @param table The table.
 * @param text The text, NUL-terminated UTF-8.
 * @return AWZ_OK or AWZ_ERROR_INVALID_ARGUMENT.
 */
AWZ_API awz_status AWZ_CALL awz_table_add_cell_text(awz_elem* table, const char* text);

/**
 * Adds a cell with text and options.
 *
 * @param table The table.
 * @param text The text, NUL-terminated UTF-8.
 * @param options The cell's options; NULL for the defaults.
 * @return AWZ_OK; AWZ_ERROR_INVALID_ARGUMENT also when the cell spans more columns than the row has
 *    left.
 */
AWZ_API awz_status AWZ_CALL awz_table_add_cell_styled(awz_elem* table, const char* text, const awz_cell_options* options);

/**
 * Adds a cell and returns its column, for images, lists or several paragraphs in a cell.
 *
 * @param table The table.
 * @param options The cell's options; NULL for the defaults. The cell holds a column, so bold,
 *    font_size and color are refused.
 * @param out_column Receives the column of the cell; may be NULL.
 * @return AWZ_OK or AWZ_ERROR_INVALID_ARGUMENT.
 */
AWZ_API awz_status AWZ_CALL awz_table_add_cell(awz_elem* table, const awz_cell_options* options, awz_elem** out_column);

/**
 * Makes a row of a table at least this tall, padding included. Content that needs more room still
 * makes the row taller. Use it for forms with fixed rows to write in.
 *
 * An empty cell is one line of its font tall anyway, padding on top. A row that is taller than a
 * page fills the page.
 *
 * @param table The table.
 * @param row The row, counted from 0 over the rows added so far, head and foot rows included.
 * @param height The least height in points, from 0 to 1000000; 0 for none.
 * @return AWZ_OK; AWZ_ERROR_INVALID_ARGUMENT for a row the table does not have yet, and for a
 *    height that is negative, not finite or too large.
 */
AWZ_API awz_status AWZ_CALL awz_table_set_row_min_height(awz_elem* table, int32_t row, double height);

/**
 * Makes the cell added last to a table at least this tall, padding included, so its row is at least
 * this tall.
 *
 * @param table The table.
 * @param height The least height in points, from 0 to 1000000; 0 for none.
 * @return AWZ_OK; AWZ_ERROR_INVALID_ARGUMENT for a height that is negative, not finite or too
 *    large, and when the table has no cell yet.
 */
AWZ_API awz_status AWZ_CALL awz_table_set_cell_min_height(awz_elem* table, double height);

/**
 * Sets the width of the column of the cell added last to a table, as a cell width does in the
 * automatic table layout of CSS. It applies to a column whose track is auto or a share (fr), and to
 * the columns of a table without tracks; a column with a width of its own keeps it. When several
 * cells of a column have a width, the widest counts. A cell that spans several columns does not set
 * a width. The width includes the cell padding.
 *
 * @param table The table.
 * @param width The width in points, from 0 to 1000000; 0 for none.
 * @return AWZ_OK; AWZ_ERROR_INVALID_ARGUMENT for a width that is negative, not finite or too large,
 *    and when the table has no cell yet.
 */
AWZ_API awz_status AWZ_CALL awz_table_set_cell_width(awz_elem* table, double width);

/**
 * Ends the current row before it is full. Use it when a cell from a row above reaches into the row.
 *
 * @param table The table.
 * @return AWZ_OK.
 */
AWZ_API awz_status AWZ_CALL awz_table_end_row(awz_elem* table);

/**
 * Sets the number of the first item of a numbered list.
 *
 * @param list The list.
 * @param start The number.
 * @return AWZ_OK.
 */
AWZ_API awz_status AWZ_CALL awz_list_set_start(awz_elem* list, int32_t start);

/**
 * Sets the indent of a list.
 *
 * @param list The list.
 * @param indent The indent in points; 18 by default.
 * @return AWZ_OK or AWZ_ERROR_INVALID_ARGUMENT.
 */
AWZ_API awz_status AWZ_CALL awz_list_set_indent(awz_elem* list, double indent);

/**
 * Adds an item with text.
 *
 * @param list The list.
 * @param text The text, NUL-terminated UTF-8.
 * @param style The style of the item; NULL for none. A refused style adds no item.
 * @param out_text Receives the text element, to style it; may be NULL.
 * @return AWZ_OK or AWZ_ERROR_INVALID_ARGUMENT.
 */
AWZ_API awz_status AWZ_CALL awz_list_add_item(awz_elem* list, const char* text, const awz_text_style* style, awz_elem** out_text);

/**
 * Adds an item and returns its column, for several paragraphs or a nested list.
 *
 * @param list The list.
 * @param out_column Receives the column of the item; may be NULL.
 * @return AWZ_OK or AWZ_ERROR_INVALID_ARGUMENT.
 */
AWZ_API awz_status AWZ_CALL awz_list_add_item_column(awz_elem* list, awz_elem** out_column);

/**
 * Sets whether the document is a tagged PDF, which it is by default.
 *
 * As IDocumentBuilder.Tagged in .NET. Headings become H1 to H6, paragraphs P, tables Table with TH
 * and TD, and images and SVG drawings Figure with their alt text. Headers and footers are
 * artifacts, outside the reading order. PDF/UA and PDF/A level a need tags. With tagging off, a
 * save with such a standard returns AWZ_ERROR_INVALID_ARGUMENT.
 *
 * @param builder The document.
 * @param tagged Non-zero to write the structure tree, so assistive technology can read the file; 0
 *    for a smaller file without it.
 * @return AWZ_OK.
 */
AWZ_API awz_status AWZ_CALL awz_builder_set_tagged(awz_builder* builder, int32_t tagged);

/**
 * Sets whether a table cell with one paragraph keeps a P element in a tagged document.
 *
 * As IDocumentBuilder.TagCellParagraphs in .NET. Both forms meet PDF/UA. An untagged document
 * ignores this setting.
 *
 * @param builder The document.
 * @param paragraphs Non-zero to keep a P in each such cell; 0, the default, puts the text straight
 *    into the TH or TD.
 * @return AWZ_OK.
 */
AWZ_API awz_status AWZ_CALL awz_builder_set_tag_cell_paragraphs(awz_builder* builder, int32_t paragraphs);

/**
 * Makes every save of the document meet PDF/A, PDF/UA, PDF/X or a combination.
 *
 * awz_builder_save, awz_builder_save_file and awz_builder_to_document then lay the document out and
 * run PdfUa.Convert, PdfA.Convert and PdfX.Convert of .NET on the file, as the .NET docs show. They
 * return AWZ_ERROR_CONFORMANCE when the file still fails, unless report_only is set. The standard
 * fonts Helvetica, Times and Courier are not embedded, and PDF/A needs every font embedded: use
 * registered fonts, or give a fallback_font.
 *
 * @param builder The document.
 * @param options The standards, with pdfa, pdfua or pdfx set, or more than one; NULL for no
 *    standard. The library copies the font and the profile.
 * @return AWZ_OK; AWZ_ERROR_INVALID_ARGUMENT when a level is unknown, no level is set, the pair
 *    cannot be met, modification_date is not ISO 8601 or set without pdfa or pdfx, or an XMP
 *    property is not valid or set without pdfa; AWZ_ERROR_DATA when the fallback font cannot be
 *    read.
 */
AWZ_API awz_status AWZ_CALL awz_builder_set_conformance(awz_builder* builder, const awz_conformance_options* options);

/**
 * Adds an area to draw on with paths, lines, fills and gradients. It takes the full width of the
 * column.
 *
 * The origin is the bottom-left corner of the area, x grows to the right and y grows upwards, in
 * points, as in PDF and the .NET canvas. Nothing is clipped at the edge of the area.
 *
 * @param column The parent column.
 * @param height The height of the area in points.
 * @param alt The description of the drawing in a tagged document, NUL-terminated UTF-8; "" marks it
 *    as decoration; NULL for none.
 * @param out_canvas Receives the canvas for the awz_canvas_* calls; may be NULL.
 * @return AWZ_OK or AWZ_ERROR_INVALID_ARGUMENT.
 */
AWZ_API awz_status AWZ_CALL awz_column_add_canvas(awz_elem* column, double height, const char* alt, awz_elem** out_canvas);

/**
 * Starts a new part of the current path at a point.
 *
 * @param canvas The canvas.
 * @param x The x coordinate in points.
 * @param y The y coordinate in points.
 * @return AWZ_OK or AWZ_ERROR_INVALID_ARGUMENT.
 */
AWZ_API awz_status AWZ_CALL awz_canvas_move_to(awz_elem* canvas, double x, double y);

/**
 * Adds a straight line from the current point to a point.
 *
 * @param canvas The canvas.
 * @param x The x coordinate of the end in points.
 * @param y The y coordinate of the end in points.
 * @return AWZ_OK; AWZ_ERROR_INVALID_ARGUMENT when the path has no current point yet.
 */
AWZ_API awz_status AWZ_CALL awz_canvas_line_to(awz_elem* canvas, double x, double y);

/**
 * Adds a cubic Bézier curve from the current point to a point.
 *
 * @param canvas The canvas.
 * @param x1 The x coordinate of the first control point.
 * @param y1 The y coordinate of the first control point.
 * @param x2 The x coordinate of the second control point.
 * @param y2 The y coordinate of the second control point.
 * @param x The x coordinate of the end.
 * @param y The y coordinate of the end.
 * @return AWZ_OK; AWZ_ERROR_INVALID_ARGUMENT when the path has no current point yet.
 */
AWZ_API awz_status AWZ_CALL awz_canvas_curve_to(awz_elem* canvas, double x1, double y1, double x2, double y2, double x, double y);

/**
 * Closes the current part of the path with a straight line back to its start.
 *
 * @param canvas The canvas.
 * @return AWZ_OK; AWZ_ERROR_INVALID_ARGUMENT when the path has no current point yet.
 */
AWZ_API awz_status AWZ_CALL awz_canvas_close_path(awz_elem* canvas);

/**
 * Adds a rectangle to the current path as a closed part of its own.
 *
 * @param canvas The canvas.
 * @param x The x coordinate of the bottom-left corner.
 * @param y The y coordinate of the bottom-left corner.
 * @param width The width in points.
 * @param height The height in points.
 * @param radius The corner radius in points; 0 for square corners.
 * @return AWZ_OK or AWZ_ERROR_INVALID_ARGUMENT.
 */
AWZ_API awz_status AWZ_CALL awz_canvas_add_rect(awz_elem* canvas, double x, double y, double width, double height, double radius);

/**
 * Adds an ellipse to the current path as a closed part of its own.
 *
 * @param canvas The canvas.
 * @param cx The x coordinate of the centre.
 * @param cy The y coordinate of the centre.
 * @param rx The horizontal radius in points.
 * @param ry The vertical radius in points; the same as rx for a circle.
 * @return AWZ_OK or AWZ_ERROR_INVALID_ARGUMENT.
 */
AWZ_API awz_status AWZ_CALL awz_canvas_add_ellipse(awz_elem* canvas, double cx, double cy, double rx, double ry);

/**
 * Paints the path built since the last paint: a fill, a line or both. The next path call starts a
 * new path.
 *
 * @param canvas The canvas.
 * @param paint The fill, gradient and line. It needs fill or stroke.
 * @return AWZ_OK; AWZ_ERROR_INVALID_ARGUMENT when the path is empty or the paint is not valid. A
 *    refused paint keeps the path.
 */
AWZ_API awz_status AWZ_CALL awz_canvas_paint(awz_elem* canvas, const awz_paint* paint);

/**
 * Adds a chart. Add its categories with awz_chart_add_category, then its series with
 * awz_chart_add_series.
 *
 * In a tagged document the chart is a figure described by alt, or by its title, kind and data.
 *
 * @param column The parent column.
 * @param kind The kind, NUL-terminated UTF-8, in any case: "column", "stacked-column", "bar"
 *    (horizontal), "line", "area", "pie", "donut" and the other names of ChartKind.ByName in .NET;
 *    NULL for "column".
 * @param height The height in points. The chart takes the full width of the column.
 * @param options The title, description, data table and value axis; NULL for none. A refused option
 *    adds no chart.
 * @param out_chart Receives the chart; may be NULL, but then no data can be added.
 * @return AWZ_OK; AWZ_ERROR_INVALID_ARGUMENT for an unknown kind or a value that is not valid.
 */
AWZ_API awz_status AWZ_CALL awz_column_add_chart(awz_elem* column, const char* kind, double height, const awz_chart_options* options, awz_elem** out_chart);

/**
 * Adds a category to a chart: a label on the category axis, or a slice of a pie.
 *
 * @param chart The chart.
 * @param label The label, NUL-terminated UTF-8.
 * @return AWZ_OK; AWZ_ERROR_INVALID_ARGUMENT once the chart has a series, because each series has
 *    one value per category.
 */
AWZ_API awz_status AWZ_CALL awz_chart_add_category(awz_elem* chart, const char* label);

/**
 * Adds a series to a chart: one value per category, in category order.
 *
 * @param chart The chart.
 * @param name The name in the legend, NUL-terminated UTF-8.
 * @param values The values. A NaN leaves a gap. The library copies them.
 * @param count The number of values; it must be the number of categories.
 * @param color The colour as #RRGGBB; NULL for the next colour of the theme.
 * @return AWZ_OK; AWZ_ERROR_INVALID_ARGUMENT for a wrong count, an infinite value or a colour that
 *    is not valid.
 */
AWZ_API awz_status AWZ_CALL awz_chart_add_series(awz_elem* chart, const char* name, const double* values, size_t count, const char* color);

/**
 * Adds a table of contents: the headings of the whole document with their page numbers.
 *
 * It lists headings from awz_column_add_heading, also those after it. A table of contents over
 * several pages moves the page numbers after it; the layout settles that.
 *
 * @param column The parent column.
 * @param options The depth, title, dotted lines and links; NULL for the defaults.
 * @return AWZ_OK or AWZ_ERROR_INVALID_ARGUMENT.
 */
AWZ_API awz_status AWZ_CALL awz_column_add_toc(awz_elem* column, const awz_toc_options* options);

/**
 * Chooses the text shaper for the text of embedded fonts in the whole process.
 *
 * As HarfBuzzShaper.Instance in .NET. The HarfBuzz shaper needs the file of the HarfBuzz library
 * (libHarfBuzzSharp.dll, libHarfBuzzSharp.so or libHarfBuzzSharp.dylib) in the folder of the
 * Awazira.PDF library. dotnet publish src/Awazira.Pdf.Native puts it there, and the library
 * packages (the C zip, the wheels, the native jars, the Go zips, the PHP library packages and the
 * files of the Rust crate) carry it next to the library. The npm packages of the Node.js entry do
 * not. Without the file, or with a HarfBuzz older than 14.0.0 (which lacks the fix for
 * GHSA-q4gc-p4hh-3765), the call returns AWZ_ERROR_UNSUPPORTED. Android and iOS have no such file,
 * so the call returns AWZ_ERROR_UNSUPPORTED there. The shaper applies to fonts registered with
 * awz_builder_add_font when the builder saves, and to the @font-face fonts of templates parsed
 * after the call. It does not apply to awz_bridge_call, which uses the managed shaper so that it
 * gives the same bytes as the browser package. The standard fonts Helvetica, Times and Courier are
 * not shaped. Call it once at start-up, before other threads make documents.
 *
 * @param shaper The shaper: AWZ_TEXT_SHAPER_MANAGED (the default) or AWZ_TEXT_SHAPER_HARFBUZZ for
 *    Devanagari and the other complex scripts.
 * @return AWZ_OK; AWZ_ERROR_UNSUPPORTED when the HarfBuzz library cannot be loaded, with the reason
 *    in the message (the shaper in use stays); AWZ_ERROR_INVALID_ARGUMENT for a value this version
 *    does not know.
 */
AWZ_API awz_status AWZ_CALL awz_text_shaper_set(awz_text_shaper shaper);

/**
 * Returns the text shaper in use.
 *
 * @return AWZ_TEXT_SHAPER_MANAGED until awz_text_shaper_set chose another.
 */
AWZ_API awz_text_shaper AWZ_CALL awz_text_shaper_get(void);

/**
 * Tells whether a text shaper can be used in this process.
 *
 * @param shaper The shaper.
 * @return 1 when awz_text_shaper_set would accept it, 0 when it would not (for HarfBuzz: the
 *    library file is missing or does not load) or the value is not known.
 */
AWZ_API int32_t AWZ_CALL awz_text_shaper_available(awz_text_shaper shaper);

#ifdef __cplusplus
}
#endif

#endif /* AWAZIRA_PDF_H */
