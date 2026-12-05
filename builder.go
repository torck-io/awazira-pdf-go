package awazirapdf

/*
#include <stdlib.h>
#include "awazira_pdf.h"

// The document builder calls, with handles as uintptr_t (see awazirapdf.go).
static awz_status go_builder_new(uintptr_t *out) { return awz_builder_new((awz_builder **)out); }
static void go_builder_free(uintptr_t b) { awz_builder_free((awz_builder *)b); }
static awz_status go_builder_set_info(uintptr_t b, const awz_builder_info *info) { return awz_builder_set_info((awz_builder *)b, info); }
static awz_status go_builder_set_base_style(uintptr_t b, const awz_text_style *style) { return awz_builder_set_base_style((awz_builder *)b, style); }
static awz_status go_builder_register_font(uintptr_t b, const char *family, const uint8_t *data, size_t length, const awz_font_options *options) { return awz_builder_register_font((awz_builder *)b, family, data, length, options); }
static awz_status go_builder_register_font_file(uintptr_t b, const char *family, const char *path, const awz_font_options *options) { return awz_builder_register_font_file((awz_builder *)b, family, path, options); }
static awz_status go_builder_add_page(uintptr_t b, awz_page_size size, const awz_page_options *options, uintptr_t *out) { return awz_builder_add_page((awz_builder *)b, size, options, (awz_page **)out); }
static awz_status go_builder_page_count(uintptr_t b, int32_t *count) { return awz_builder_page_count((awz_builder *)b, count); }
static awz_status go_builder_save(uintptr_t b, uint8_t **pdf, size_t *length) { return awz_builder_save((awz_builder *)b, pdf, length); }
static awz_status go_builder_save_file(uintptr_t b, const char *path) { return awz_builder_save_file((awz_builder *)b, path); }
static awz_status go_builder_to_document(uintptr_t b, uintptr_t *out) { return awz_builder_to_document((awz_builder *)b, (awz_document **)out); }
static awz_status go_builder_set_tagged(uintptr_t b, int32_t tagged) { return awz_builder_set_tagged((awz_builder *)b, tagged); }
static awz_status go_builder_set_tag_cell_paragraphs(uintptr_t b, int32_t paragraphs) { return awz_builder_set_tag_cell_paragraphs((awz_builder *)b, paragraphs); }
static awz_status go_builder_set_conformance(uintptr_t b, const awz_conformance_options *options) { return awz_builder_set_conformance((awz_builder *)b, options); }

static awz_status go_page_set_size(uintptr_t p, double width, double height) { return awz_page_set_size((awz_page *)p, width, height); }
static awz_status go_page_set_landscape(uintptr_t p, int32_t landscape) { return awz_page_set_landscape((awz_page *)p, landscape); }
static awz_status go_page_set_margins(uintptr_t p, double top, double right, double bottom, double left) { return awz_page_set_margins((awz_page *)p, top, right, bottom, left); }
static awz_status go_page_content(uintptr_t p, uintptr_t *out) { return awz_page_content((awz_page *)p, (awz_elem **)out); }
static awz_status go_page_header(uintptr_t p, uintptr_t *out) { return awz_page_header((awz_page *)p, (awz_elem **)out); }
static awz_status go_page_footer(uintptr_t p, uintptr_t *out) { return awz_page_footer((awz_page *)p, (awz_elem **)out); }

static awz_status go_elem_set_align(uintptr_t e, awz_align align) { return awz_elem_set_align((awz_elem *)e, align); }
static awz_status go_elem_set_margins(uintptr_t e, double left, double right) { return awz_elem_set_margins((awz_elem *)e, left, right); }
static awz_status go_column_set_padding(uintptr_t c, double top, double right, double bottom, double left) { return awz_column_set_padding((awz_elem *)c, top, right, bottom, left); }
static awz_status go_column_add_column(uintptr_t c, uintptr_t *out) { return awz_column_add_column((awz_elem *)c, (awz_elem **)out); }
static awz_status go_column_set_box(uintptr_t c, const awz_box_options *options) { return awz_column_set_box((awz_elem *)c, options); }
static awz_status go_column_set_keep_together(uintptr_t c, int32_t keep) { return awz_column_set_keep_together((awz_elem *)c, keep); }
static awz_status go_column_add_row(uintptr_t c, const awz_row_options *options, uintptr_t *out) { return awz_column_add_row((awz_elem *)c, options, (awz_elem **)out); }
static awz_status go_column_add_columns(uintptr_t c, int32_t count, const awz_columns_options *options, uintptr_t *out) { return awz_column_add_columns((awz_elem *)c, count, options, (awz_elem **)out); }
static awz_status go_row_set_tracks(uintptr_t r, const char *tracks) { return awz_row_set_tracks((awz_elem *)r, tracks); }
static awz_status go_row_set_gap(uintptr_t r, double gap) { return awz_row_set_gap((awz_elem *)r, gap); }
static awz_status go_row_set_cell_width(uintptr_t r, double width) { return awz_row_set_cell_width((awz_elem *)r, width); }
static awz_status go_row_add_column(uintptr_t r, const awz_cell_options *options, uintptr_t *out) { return awz_row_add_column((awz_elem *)r, options, (awz_elem **)out); }
static awz_status go_column_add_text(uintptr_t c, const char *text, const awz_text_style *style, uintptr_t *out) { return awz_column_add_text((awz_elem *)c, text, style, (awz_elem **)out); }
static awz_status go_column_add_heading(uintptr_t c, int32_t level, const char *text, const awz_text_style *style, uintptr_t *out) { return awz_column_add_heading((awz_elem *)c, level, text, style, (awz_elem **)out); }
static awz_status go_column_add_space(uintptr_t c, double height) { return awz_column_add_space((awz_elem *)c, height); }
static awz_status go_column_add_page_break(uintptr_t c) { return awz_column_add_page_break((awz_elem *)c); }
static awz_status go_column_add_page_break_to(uintptr_t c, awz_break_to side, int32_t suppress) { return awz_column_add_page_break_to((awz_elem *)c, side, suppress); }
static awz_status go_column_add_blank_page(uintptr_t c, int32_t suppress) { return awz_column_add_blank_page((awz_elem *)c, suppress); }
static awz_status go_column_add_image(uintptr_t c, const uint8_t *data, size_t length, const awz_image_options *options, uintptr_t *out) { return awz_column_add_image((awz_elem *)c, data, length, options, (awz_elem **)out); }
static awz_status go_column_add_image_file(uintptr_t c, const char *path, const awz_image_options *options, uintptr_t *out) { return awz_column_add_image_file((awz_elem *)c, path, options, (awz_elem **)out); }
static awz_status go_column_add_svg(uintptr_t c, const char *markup, const awz_image_options *options, uintptr_t *out) { return awz_column_add_svg((awz_elem *)c, markup, options, (awz_elem **)out); }
static awz_status go_column_add_table(uintptr_t c, int32_t columns, const awz_table_options *options, uintptr_t *out) { return awz_column_add_table((awz_elem *)c, columns, options, (awz_elem **)out); }
static awz_status go_column_add_list(uintptr_t c, awz_list_style style, const awz_list_options *options, uintptr_t *out) { return awz_column_add_list((awz_elem *)c, style, options, (awz_elem **)out); }
static awz_status go_column_add_canvas(uintptr_t c, double height, const char *alt, uintptr_t *out) { return awz_column_add_canvas((awz_elem *)c, height, alt, (awz_elem **)out); }
static awz_status go_column_add_chart(uintptr_t c, const char *kind, double height, const awz_chart_options *options, uintptr_t *out) { return awz_column_add_chart((awz_elem *)c, kind, height, options, (awz_elem **)out); }
static awz_status go_column_add_toc(uintptr_t c, const awz_toc_options *options) { return awz_column_add_toc((awz_elem *)c, options); }

static awz_status go_text_set_style(uintptr_t t, const awz_text_style *style) { return awz_text_set_style((awz_elem *)t, style); }
static awz_status go_text_set_font(uintptr_t t, const char *family) { return awz_text_set_font((awz_elem *)t, family); }
static awz_status go_text_set_size(uintptr_t t, double points) { return awz_text_set_size((awz_elem *)t, points); }
static awz_status go_text_set_bold(uintptr_t t, int32_t bold) { return awz_text_set_bold((awz_elem *)t, bold); }
static awz_status go_text_set_italic(uintptr_t t, int32_t italic) { return awz_text_set_italic((awz_elem *)t, italic); }
static awz_status go_text_set_color(uintptr_t t, const char *color) { return awz_text_set_color((awz_elem *)t, color); }
static awz_status go_text_set_line_height(uintptr_t t, double multiple) { return awz_text_set_line_height((awz_elem *)t, multiple); }
static awz_status go_text_set_spacing(uintptr_t t, double before, double after) { return awz_text_set_spacing((awz_elem *)t, before, after); }
static awz_status go_text_append(uintptr_t t, const char *value, const awz_text_style *style) { return awz_text_append((awz_elem *)t, value, style); }
static awz_status go_text_append_page_number(uintptr_t t) { return awz_text_append_page_number((awz_elem *)t); }
static awz_status go_text_append_page_count(uintptr_t t) { return awz_text_append_page_count((awz_elem *)t); }

static awz_status go_table_set_tracks(uintptr_t t, const char *tracks) { return awz_table_set_tracks((awz_elem *)t, tracks); }
static awz_status go_table_set_head_foot(uintptr_t t, int32_t head, int32_t foot) { return awz_table_set_head_foot((awz_elem *)t, head, foot); }
static awz_status go_table_set_column_align(uintptr_t t, int32_t column, awz_align align) { return awz_table_set_column_align((awz_elem *)t, column, align); }
static awz_status go_table_set_lines(uintptr_t t, int32_t lines, const char *color, double width) { return awz_table_set_lines((awz_elem *)t, lines, color, width); }
static awz_status go_table_set_padding(uintptr_t t, double horizontal, double vertical) { return awz_table_set_padding((awz_elem *)t, horizontal, vertical); }
static awz_status go_table_set_zebra(uintptr_t t, const char *color) { return awz_table_set_zebra((awz_elem *)t, color); }
static awz_status go_table_set_spacing(uintptr_t t, double before, double after) { return awz_table_set_spacing((awz_elem *)t, before, after); }
static awz_status go_table_add_cell_text(uintptr_t t, const char *text) { return awz_table_add_cell_text((awz_elem *)t, text); }
static awz_status go_table_add_cell_styled(uintptr_t t, const char *text, const awz_cell_options *options) { return awz_table_add_cell_styled((awz_elem *)t, text, options); }
static awz_status go_table_add_cell(uintptr_t t, const awz_cell_options *options, uintptr_t *out) { return awz_table_add_cell((awz_elem *)t, options, (awz_elem **)out); }
static awz_status go_table_end_row(uintptr_t t) { return awz_table_end_row((awz_elem *)t); }
static awz_status go_table_set_row_min_height(uintptr_t t, int32_t row, double height) { return awz_table_set_row_min_height((awz_elem *)t, row, height); }
static awz_status go_table_set_cell_min_height(uintptr_t t, double height) { return awz_table_set_cell_min_height((awz_elem *)t, height); }
static awz_status go_table_set_cell_width(uintptr_t t, double width) { return awz_table_set_cell_width((awz_elem *)t, width); }

static awz_status go_list_set_start(uintptr_t l, int32_t start) { return awz_list_set_start((awz_elem *)l, start); }
static awz_status go_list_set_indent(uintptr_t l, double indent) { return awz_list_set_indent((awz_elem *)l, indent); }
static awz_status go_list_add_item(uintptr_t l, const char *text, const awz_text_style *style, uintptr_t *out) { return awz_list_add_item((awz_elem *)l, text, style, (awz_elem **)out); }
static awz_status go_list_add_item_column(uintptr_t l, uintptr_t *out) { return awz_list_add_item_column((awz_elem *)l, (awz_elem **)out); }

static awz_status go_canvas_move_to(uintptr_t c, double x, double y) { return awz_canvas_move_to((awz_elem *)c, x, y); }
static awz_status go_canvas_line_to(uintptr_t c, double x, double y) { return awz_canvas_line_to((awz_elem *)c, x, y); }
static awz_status go_canvas_curve_to(uintptr_t c, double x1, double y1, double x2, double y2, double x, double y) { return awz_canvas_curve_to((awz_elem *)c, x1, y1, x2, y2, x, y); }
static awz_status go_canvas_close_path(uintptr_t c) { return awz_canvas_close_path((awz_elem *)c); }
static awz_status go_canvas_add_rect(uintptr_t c, double x, double y, double width, double height, double radius) { return awz_canvas_add_rect((awz_elem *)c, x, y, width, height, radius); }
static awz_status go_canvas_add_ellipse(uintptr_t c, double cx, double cy, double rx, double ry) { return awz_canvas_add_ellipse((awz_elem *)c, cx, cy, rx, ry); }
static awz_status go_canvas_paint(uintptr_t c, const awz_paint *paint) { return awz_canvas_paint((awz_elem *)c, paint); }
static awz_status go_chart_add_category(uintptr_t c, const char *label) { return awz_chart_add_category((awz_elem *)c, label); }
static awz_status go_chart_add_series(uintptr_t c, const char *name, const double *values, size_t count, const char *color) { return awz_chart_add_series((awz_elem *)c, name, values, count, color); }
*/
import "C"

import (
	"math"
	"sync"
	"unsafe"
)

// PageSize is a standard paper size.
type PageSize int

// The paper sizes, upright. Turn a page with PageOptions.Landscape.
const (
	PageA0      PageSize = C.AWZ_PAGE_A0      // 841 x 1189 mm
	PageA1      PageSize = C.AWZ_PAGE_A1      // 594 x 841 mm
	PageA2      PageSize = C.AWZ_PAGE_A2      // 420 x 594 mm
	PageA3      PageSize = C.AWZ_PAGE_A3      // 297 x 420 mm
	PageA4      PageSize = C.AWZ_PAGE_A4      // 210 x 297 mm
	PageA5      PageSize = C.AWZ_PAGE_A5      // 148 x 210 mm
	PageA6      PageSize = C.AWZ_PAGE_A6      // 105 x 148 mm
	PageB4      PageSize = C.AWZ_PAGE_B4      // 250 x 353 mm
	PageB5      PageSize = C.AWZ_PAGE_B5      // 176 x 250 mm
	PageLetter  PageSize = C.AWZ_PAGE_LETTER  // 8.5 x 11 in
	PageLegal   PageSize = C.AWZ_PAGE_LEGAL   // 8.5 x 14 in
	PageTabloid PageSize = C.AWZ_PAGE_TABLOID // 11 x 17 in
)

// Align is the horizontal alignment of a paragraph, an image or a column.
type Align int

// The horizontal alignments. AlignDefault, the zero value, keeps the alignment of the parent.
const (
	AlignDefault Align = C.AWZ_ALIGN_DEFAULT // the alignment of the parent
	AlignLeft    Align = C.AWZ_ALIGN_LEFT    // to the left edge
	AlignCenter  Align = C.AWZ_ALIGN_CENTER  // centred
	AlignRight   Align = C.AWZ_ALIGN_RIGHT   // to the right edge
	AlignJustify Align = C.AWZ_ALIGN_JUSTIFY // to both edges
)

// BreakTo is the page that content continues on after a page break.
type BreakTo int

// The sides of a page break. BreakToNext, the zero value, is a plain page break.
const (
	BreakToNext  BreakTo = C.AWZ_BREAK_TO_NEXT  // the next page, on either side
	BreakToRight BreakTo = C.AWZ_BREAK_TO_RIGHT // a right-hand page: a page with an odd number
	BreakToLeft  BreakTo = C.AWZ_BREAK_TO_LEFT  // a left-hand page: a page with an even number
)

// VAlign is the vertical alignment of a table cell or a column of a row.
type VAlign int

// The vertical alignments. VAlignDefault, the zero value, is the top.
const (
	VAlignDefault VAlign = C.AWZ_VALIGN_DEFAULT // the default: the top
	VAlignTop     VAlign = C.AWZ_VALIGN_TOP     // at the top
	VAlignMiddle  VAlign = C.AWZ_VALIGN_MIDDLE  // in the middle
	VAlignBottom  VAlign = C.AWZ_VALIGN_BOTTOM  // at the bottom
)

// ListStyle is the marker of a list.
type ListStyle int

// The list markers.
const (
	ListBullet  ListStyle = C.AWZ_LIST_BULLET  // a bullet before each item
	ListDecimal ListStyle = C.AWZ_LIST_DECIMAL // 1., 2., 3. before the items
)

// TableLines says which lines a table draws. Combine the values with |.
type TableLines int

// The lines of a table.
const (
	LinesNone    TableLines = C.AWZ_LINES_NONE    // no lines
	LinesOuter   TableLines = C.AWZ_LINES_OUTER   // the frame around the table
	LinesHead    TableLines = C.AWZ_LINES_HEAD    // the line below the head
	LinesRows    TableLines = C.AWZ_LINES_ROWS    // the lines between rows
	LinesColumns TableLines = C.AWZ_LINES_COLUMNS // the lines between columns
	LinesAll     TableLines = C.AWZ_LINES_ALL     // every line
)

// Gradient is the kind of fill of a canvas path.
type Gradient int

// The fills. GradientNone, the zero value, fills with one colour.
const (
	GradientNone   Gradient = C.AWZ_GRADIENT_NONE   // one colour
	GradientLinear Gradient = C.AWZ_GRADIENT_LINEAR // a straight gradient across the path
	GradientRadial Gradient = C.AWZ_GRADIENT_RADIAL // a round gradient from the centre to the edge
)

// StyleSet names the fields of a TextStyle whose zero value is meant. Combine the values with |.
type StyleSet uint32

// The TextStyle fields that can be set to zero or false.
const (
	StyleSetFontSize    StyleSet = C.AWZ_STYLE_SET_FONT_SIZE    // FontSize
	StyleSetLineHeight  StyleSet = C.AWZ_STYLE_SET_LINE_HEIGHT  // LineHeight
	StyleSetBold        StyleSet = C.AWZ_STYLE_SET_BOLD         // Bold: false turns bold off
	StyleSetItalic      StyleSet = C.AWZ_STYLE_SET_ITALIC       // Italic: false turns italic off
	StyleSetUnderline   StyleSet = C.AWZ_STYLE_SET_UNDERLINE    // Underline
	StyleSetStrike      StyleSet = C.AWZ_STYLE_SET_STRIKE       // Strike
	StyleSetSpaceBefore StyleSet = C.AWZ_STYLE_SET_SPACE_BEFORE // SpaceBefore: 0 removes the space
	StyleSetSpaceAfter  StyleSet = C.AWZ_STYLE_SET_SPACE_AFTER  // SpaceAfter: 0 removes the space
)

// ImageSet names the fields of ImageOptions whose zero value is meant.
type ImageSet uint32

// The ImageOptions fields that can be set to zero.
const (
	ImageSetWidth  ImageSet = C.AWZ_IMAGE_SET_WIDTH  // Width
	ImageSetHeight ImageSet = C.AWZ_IMAGE_SET_HEIGHT // Height
)

// CellSet names the fields of CellOptions whose zero value is meant.
type CellSet uint32

// The CellOptions fields that can be set to zero or false.
const (
	CellSetSpan     CellSet = C.AWZ_CELL_SET_SPAN      // Span
	CellSetRowSpan  CellSet = C.AWZ_CELL_SET_ROW_SPAN  // RowSpan
	CellSetBold     CellSet = C.AWZ_CELL_SET_BOLD      // Bold: false turns bold off
	CellSetFontSize CellSet = C.AWZ_CELL_SET_FONT_SIZE // FontSize
)

// BoxSet names the fields of BoxOptions whose zero value is meant.
type BoxSet uint32

// The BoxOptions fields that can be set to zero.
const (
	BoxSetPadding     BoxSet = C.AWZ_BOX_SET_PADDING      // Padding
	BoxSetStrokeWidth BoxSet = C.AWZ_BOX_SET_STROKE_WIDTH // StrokeWidth
	BoxSetRadius      BoxSet = C.AWZ_BOX_SET_RADIUS       // Radius
	BoxSetSpaceBefore BoxSet = C.AWZ_BOX_SET_SPACE_BEFORE // SpaceBefore
	BoxSetSpaceAfter  BoxSet = C.AWZ_BOX_SET_SPACE_AFTER  // SpaceAfter
)

// PageSet names the fields of PageOptions whose zero value is meant.
type PageSet uint32

// The PageOptions fields that can be set to zero or false.
const (
	PageSetWidth     PageSet = C.AWZ_PAGE_SET_WIDTH     // Width
	PageSetHeight    PageSet = C.AWZ_PAGE_SET_HEIGHT    // Height
	PageSetLandscape PageSet = C.AWZ_PAGE_SET_LANDSCAPE // Landscape: false keeps the page upright
	PageSetMargins   PageSet = C.AWZ_PAGE_SET_MARGINS   // all four margins, also when they are 0
)

// BorderStyle is how the rule between flowing columns is drawn; CSS calls it column-rule-style.
type BorderStyle int

// The styles of a column rule.
const (
	BorderSolid  BorderStyle = C.AWZ_BORDER_SOLID  // one solid line; the default
	BorderDashed BorderStyle = C.AWZ_BORDER_DASHED // dashes three times as long as the line is wide
	BorderDotted BorderStyle = C.AWZ_BORDER_DOTTED // round dots as wide as the line
	BorderDouble BorderStyle = C.AWZ_BORDER_DOUBLE // two solid lines with a gap between them
	BorderGroove BorderStyle = C.AWZ_BORDER_GROOVE // two shades that look carved into the page
	BorderRidge  BorderStyle = C.AWZ_BORDER_RIDGE  // two shades that look raised from the page
	BorderInset  BorderStyle = C.AWZ_BORDER_INSET  // drawn as BorderRidge, as CSS draws an inset column rule
	BorderOutset BorderStyle = C.AWZ_BORDER_OUTSET // drawn as BorderGroove, as CSS draws an outset column rule
)

// ColumnsSet names the fields of ColumnsOptions whose zero value is meant.
type ColumnsSet uint32

// The ColumnsOptions fields that can be set to zero.
const (
	ColumnsSetGap       ColumnsSet = C.AWZ_COLUMNS_SET_GAP        // Gap
	ColumnsSetRuleWidth ColumnsSet = C.AWZ_COLUMNS_SET_RULE_WIDTH // RuleWidth
)

// RowSet names the fields of RowOptions whose zero value is meant.
type RowSet uint32

// The RowOptions fields that can be set to zero.
const (
	RowSetGap RowSet = C.AWZ_ROW_SET_GAP // Gap
)

// TableSet names the fields of TableOptions whose zero value is meant.
type TableSet uint32

// The TableOptions fields that can be set to zero.
const (
	TableSetLines       TableSet = C.AWZ_TABLE_SET_LINES        // Lines: LinesNone removes the default lines
	TableSetLineWidth   TableSet = C.AWZ_TABLE_SET_LINE_WIDTH   // LineWidth
	TableSetPadding     TableSet = C.AWZ_TABLE_SET_PADDING      // PaddingHorizontal and PaddingVertical
	TableSetSpaceBefore TableSet = C.AWZ_TABLE_SET_SPACE_BEFORE // SpaceBefore
	TableSetSpaceAfter  TableSet = C.AWZ_TABLE_SET_SPACE_AFTER  // SpaceAfter
)

// ListSet names the fields of ListOptions whose zero value is meant.
type ListSet uint32

// The ListOptions fields that can be set to zero.
const (
	ListSetStart  ListSet = C.AWZ_LIST_SET_START  // Start
	ListSetIndent ListSet = C.AWZ_LIST_SET_INDENT // Indent
)

// PaintSet names the fields of Paint whose zero value is meant.
type PaintSet uint32

// The Paint fields that can be set to zero.
const (
	PaintSetOpacity PaintSet = C.AWZ_PAINT_SET_OPACITY // Opacity: 0 is invisible
)

// ChartSet names the fields of ChartOptions whose zero value is meant.
type ChartSet uint32

// The ChartOptions fields that can be set to zero or false.
const (
	ChartSetValueMin ChartSet = C.AWZ_CHART_SET_VALUE_MIN // ValueMin
	ChartSetValueMax ChartSet = C.AWZ_CHART_SET_VALUE_MAX // ValueMax
)

// TOCSet names the fields of TOCOptions whose zero value is meant.
type TOCSet uint32

// The TOCOptions fields that can be set to false.
const (
	TOCSetLeaders TOCSet = C.AWZ_TOC_SET_LEADERS // Leaders: false removes the dotted lines
	TOCSetLinks   TOCSet = C.AWZ_TOC_SET_LINKS   // Links: false makes the entries plain text
)

// BuilderInfo is the document information that viewers and search engines show. An empty field is
// left out.
type BuilderInfo struct {
	Title    string // the title, shown in the title bar of most viewers
	Author   string // the author
	Subject  string // the subject
	Keywords string // the keywords, separated by commas
	Creator  string // the program that made the content
	Lang     string // the language of the text, such as en-GB
}

// TextStyle is the look of text. A zero field is unset and keeps the value of the parent, unless
// Set names it. A piece of a paragraph takes no line height, alignment or spacing; the base style
// takes no alignment or spacing.
type TextStyle struct {
	Set         StyleSet // the fields that are set although they are zero or false
	Font        string   // Helvetica, Times, Courier or a family from RegisterFont
	FontSize    float64  // the font size in points
	Color       string   // the colour as #RRGGBB
	LineHeight  float64  // the line height as a multiple of the font size
	Bold        bool     // bold text
	Italic      bool     // italic text
	Underline   bool     // underlined text
	Strike      bool     // struck-through text
	Align       Align    // the alignment of a paragraph or heading
	SpaceBefore float64  // the space above a paragraph or heading, in points
	SpaceAfter  float64  // the space below a paragraph or heading, in points
}

// ImageOptions is the size, place and description of an image or SVG drawing. A zero field is
// unset, unless Set names it. With Width or Height alone, the image keeps its proportions.
type ImageOptions struct {
	Set    ImageSet // the fields that are set although they are zero
	Width  float64  // the width in points
	Height float64  // the height in points
	Align  Align    // the place in the column
	Alt    string   // the description for screen readers; empty for none
	// Decorative marks the image as decoration, which screen readers skip. Alt must be empty.
	Decorative bool
}

// CellOptions is the span and look of a table cell or a column of a row. A zero field is unset,
// unless Set names it.
type CellOptions struct {
	Set      CellSet // the fields that are set although they are zero or false
	Span     int     // the number of columns the cell covers; 1 when unset
	RowSpan  int     // the number of rows the cell covers; 1 when unset
	Align    Align   // the horizontal alignment of the content
	Vertical VAlign  // the vertical alignment of the content
	Fill     string  // the background colour as #RRGGBB
	Bold     bool    // bold text
	FontSize float64 // the font size in points
	Color    string  // the text colour as #RRGGBB
}

// BoxOptions is the box around a column: padding, background, frame and rounded corners. A zero
// field is unset, unless Set names it.
type BoxOptions struct {
	Set         BoxSet  // the fields that are set although they are zero
	Padding     float64 // the space between the frame and the content, in points
	Fill        string  // the background colour as #RRGGBB
	Stroke      string  // the frame colour as #RRGGBB
	StrokeWidth float64 // the frame width in points
	Radius      float64 // the radius of the corners in points
	SpaceBefore float64 // the space above the box, in points
	SpaceAfter  float64 // the space below the box, in points
}

// PageOptions is the size and the margins of a run of pages, in points. A zero field is unset,
// unless Set names it.
type PageOptions struct {
	Set          PageSet // the fields that are set although they are zero or false
	Width        float64 // a page width in place of the paper size
	Height       float64 // a page height in place of the paper size
	Landscape    bool    // turn the page on its long side
	MarginTop    float64 // the top margin
	MarginRight  float64 // the right margin
	MarginBottom float64 // the bottom margin
	MarginLeft   float64 // the left margin
}

// ColumnsOptions is the gap, the balance and the rule of flowing columns. A zero field is unset,
// unless Set names it.
type ColumnsOptions struct {
	Set             ColumnsSet  // the fields that are set although they are zero
	Gap             float64     // the space between two columns in points; 12 when unset
	FillInOrder     bool        // fill the columns of the last page one after the other instead of making them equally long
	RuleColor       string      // the colour of a rule in the middle of each gap, as #RRGGBB; no rule when empty
	RuleWidth       float64     // the width of the rule in points; 0.5 when unset
	RuleStyle       BorderStyle // how the rule is drawn: dashed, dotted, double or in two shades
	VerticalJustify bool        // spread the lines of a full column to fill its height
}

// RowOptions is the tracks and the gap of a row. A zero field is unset, unless Set names it.
type RowOptions struct {
	Set    RowSet  // the fields that are set although they are zero
	Tracks string  // the column widths as in AXT: points, percent, fr or auto, such as "1fr 120"
	Gap    float64 // the space between the columns, in points
}

// TableOptions is the columns, lines and spacing of a table. A zero field is unset, unless Set
// names it.
type TableOptions struct {
	Set               TableSet   // the fields that are set although they are zero
	Tracks            string     // the column widths as in AXT, such as "1fr 60 90"
	ColumnAlign       []Align    // the alignment of each column; nil, or one entry per column
	Lines             TableLines // the lines to draw
	LineColor         string     // the line colour as #RRGGBB
	LineWidth         float64    // the line width in points
	PaddingHorizontal float64    // the space left and right in each cell, in points
	PaddingVertical   float64    // the space above and below in each cell, in points
	Zebra             string     // the background of every second body row, as #RRGGBB
	SpaceBefore       float64    // the space above the table, in points
	SpaceAfter        float64    // the space below the table, in points
	Head              int        // the number of head rows, repeated on every page
	Foot              int        // the number of foot rows, after the body
}

// ListOptions is the first number and the indent of a list. A zero field is unset, unless Set
// names it.
type ListOptions struct {
	Set    ListSet // the fields that are set although they are zero
	Start  int     // the number of the first item of a numbered list
	Indent float64 // the space before the text of each item, in points
}

// FontOptions says which face of a family a registered font is.
type FontOptions struct {
	Bold      bool // the bold face
	Italic    bool // the italic face
	FaceIndex int  // the font of a TrueType collection (.ttc); 0 for a single font
}

// Paint is how a canvas paints its path: a fill, a line or both. A zero field is unset, unless Set
// names it.
type Paint struct {
	Set           PaintSet // the fields that are set although they are zero
	Fill          string   // the fill colour as #RRGGBB, or the first colour of a gradient; empty for no fill
	FillTo        string   // the last colour of a gradient
	Gradient      Gradient // the kind of fill
	GradientAngle float64  // the direction of a linear gradient in degrees, counter-clockwise; 90 runs upwards
	Stroke        string   // the line colour as #RRGGBB; empty for no line
	StrokeWidth   float64  // the line width in points; 1 when unset
	EvenOdd       bool     // fill with the even-odd rule, so an inner shape cuts a hole
	Opacity       float64  // the opacity from 0 to 1; 1 when unset
}

// ChartOptions is the title, description and value axis of a chart. A zero field is unset, unless
// Set names it.
type ChartOptions struct {
	Set       ChartSet // the fields that are set although they are zero
	Title     string   // the title above the chart
	Alt       string   // the description in a tagged document; empty describes it from its title, kind and data
	DataTable bool     // add a table with the data below the chart
	ValueMin  float64  // the lower end of the value axis; from the data when unset
	ValueMax  float64  // the upper end of the value axis; from the data when unset
}

// TOCOptions is the depth, title and look of a table of contents. A zero field is unset, unless
// Set names it.
type TOCOptions struct {
	Set     TOCSet // the fields that are set although they are zero or false
	Depth   int    // the deepest heading level listed, 1 to 6; 3 when unset
	Title   string // the title above the entries; empty for the default title
	Leaders bool   // a dotted line from each entry to its page number; on when unset
	Links   bool   // each entry links to its heading; on when unset
}

// Builder builds a PDF document from pages, columns, rows, text, images, tables, lists, drawings
// and charts, without a template. It owns every Page and element made from it: Close frees them
// all. It is safe for use by several goroutines; the calls on one builder wait for each other.
type Builder struct {
	lock   sync.RWMutex
	handle C.uintptr_t
}

// node is an element of a builder: a column, row, paragraph, table, list, image, canvas or chart.
type node struct {
	builder *Builder
	handle  C.uintptr_t
}

// Page is a run of pages: content that does not fit continues on more pages of the same kind.
type Page struct{ node }

// Column holds content from top to bottom: the content, header and footer of a page, a column of
// a row, a table cell or a list item.
type Column struct{ node }

// Row puts columns side by side.
type Row struct{ node }

// Paragraph is a paragraph or a heading. Append adds pieces with a style of their own.
type Paragraph struct{ node }

// Table is a table. Cells fill the rows from left to right.
type Table struct{ node }

// List is a bulleted or numbered list.
type List struct{ node }

// Image is an image or an SVG drawing.
type Image struct{ node }

// Canvas is an area to draw on with paths. The origin is its bottom-left corner, x grows to the
// right and y upwards, in points.
type Canvas struct{ node }

// Chart is a chart. Add its categories first, then its series.
type Chart struct{ node }

// NewBuilder creates an empty document. Call Close when you are done.
func NewBuilder() (*Builder, error) {
	if err := checkAbi(); err != nil {
		return nil, err
	}
	b := &Builder{}
	if err := call(func() C.awz_status { return C.go_builder_new(&b.handle) }); err != nil {
		return nil, err
	}
	return b, nil
}

// Close frees the document with all its pages and elements. Every Page and element of it stops
// working. Closing it twice does nothing.
func (b *Builder) Close() error {
	b.lock.Lock()
	defer b.lock.Unlock()
	if b.handle != 0 {
		C.go_builder_free(b.handle)
		b.handle = 0
	}
	return nil
}

// run makes one call while the builder is open. The library makes calls on one document wait for
// each other, so a read lock is enough; Close takes the write lock.
func (b *Builder) run(native func(handle C.uintptr_t) C.awz_status) error {
	b.lock.RLock()
	defer b.lock.RUnlock()
	if b.handle == 0 {
		return ErrClosed
	}
	return call(func() C.awz_status { return native(b.handle) })
}

// run makes one call on an element while its builder is open. A node with handle 0 stands for the
// builder itself.
func (n node) run(native func(handle C.uintptr_t) C.awz_status) error {
	if n.builder == nil {
		return ErrClosed
	}
	return n.builder.run(func(builder C.uintptr_t) C.awz_status {
		if n.handle == 0 {
			return native(builder) // the builder itself
		}
		return native(n.handle)
	})
}

// child makes a call that creates an element and returns it.
func (n node) child(native func(handle C.uintptr_t, out *C.uintptr_t) C.awz_status) (node, error) {
	var out C.uintptr_t
	if err := n.run(func(handle C.uintptr_t) C.awz_status { return native(handle, &out) }); err != nil {
		return node{}, err
	}
	return node{builder: n.builder, handle: out}, nil
}

// withText makes a call with one text; empty gives NULL when optional is true.
func (n node) withText(value string, optional bool, native func(handle C.uintptr_t, text *C.char) C.awz_status) error {
	var blocks cBlocks
	defer blocks.free()
	text, err := blocks.required(value, optional)
	if err != nil {
		return err
	}
	return n.run(func(handle C.uintptr_t) C.awz_status { return native(handle, text) })
}

// required copies a text to C memory. An empty text gives NULL when optional is true, and an
// empty C string otherwise.
func (b *cBlocks) required(value string, optional bool) (*C.char, error) {
	if optional || value != "" {
		return b.text(value)
	}
	text, err := b.zeroed(1)
	return (*C.char)(text), err
}

// count checks a count or a number for an int32_t argument.
func count(value int, name string) (C.int32_t, error) {
	if int64(value) < math.MinInt32 || int64(value) > math.MaxInt32 {
		return 0, invalidArgument(name + " is out of range")
	}
	return C.int32_t(value), nil
}

func (s *TextStyle) native(blocks *cBlocks) (*C.awz_text_style, error) {
	if s == nil {
		return nil, nil
	}
	native := &C.awz_text_style{}
	native.size = C.size_t(unsafe.Sizeof(*native))
	native.set = C.uint32_t(s.Set)
	var err error
	if native.font, err = blocks.text(s.Font); err != nil {
		return nil, err
	}
	if native.color, err = blocks.text(s.Color); err != nil {
		return nil, err
	}
	native.font_size = C.double(s.FontSize)
	native.line_height = C.double(s.LineHeight)
	native.bold = cBool(s.Bold)
	native.italic = cBool(s.Italic)
	native.underline = cBool(s.Underline)
	native.strike = cBool(s.Strike)
	native.align = C.awz_align(s.Align)
	native.space_before = C.double(s.SpaceBefore)
	native.space_after = C.double(s.SpaceAfter)
	return native, nil
}

func (o *ImageOptions) native(blocks *cBlocks) (*C.awz_image_options, error) {
	if o == nil {
		return nil, nil
	}
	native := &C.awz_image_options{}
	native.size = C.size_t(unsafe.Sizeof(*native))
	native.set = C.uint32_t(o.Set)
	native.width = C.double(o.Width)
	native.height = C.double(o.Height)
	native.align = C.awz_align(o.Align)
	if o.Decorative && o.Alt != "" {
		return nil, invalidArgument("a decorative image takes no Alt text")
	}
	// The C interface marks decoration with an empty alt text, and no alt text with NULL.
	alt, err := blocks.required(o.Alt, !o.Decorative)
	if err != nil {
		return nil, err
	}
	native.alt = alt
	return native, nil
}

func (o *CellOptions) native(blocks *cBlocks) (*C.awz_cell_options, error) {
	if o == nil {
		return nil, nil
	}
	span, err := count(o.Span, "Span")
	if err != nil {
		return nil, err
	}
	rowSpan, err := count(o.RowSpan, "RowSpan")
	if err != nil {
		return nil, err
	}
	native := &C.awz_cell_options{}
	native.size = C.size_t(unsafe.Sizeof(*native))
	native.set = C.uint32_t(o.Set)
	native.span = span
	native.row_span = rowSpan
	native.align = C.awz_align(o.Align)
	native.vertical = C.awz_valign(o.Vertical)
	if native.fill, err = blocks.text(o.Fill); err != nil {
		return nil, err
	}
	native.bold = cBool(o.Bold)
	native.font_size = C.double(o.FontSize)
	if native.color, err = blocks.text(o.Color); err != nil {
		return nil, err
	}
	return native, nil
}

// SetInfo sets the document information shown by viewers and search engines.
func (b *Builder) SetInfo(info BuilderInfo) error {
	var blocks cBlocks
	defer blocks.free()
	native := &C.awz_builder_info{}
	native.size = C.size_t(unsafe.Sizeof(*native))
	if err := blocks.texts([]textField{
		{info.Title, &native.title},
		{info.Author, &native.author},
		{info.Subject, &native.subject},
		{info.Keywords, &native.keywords},
		{info.Creator, &native.creator},
		{info.Lang, &native.lang},
	}); err != nil {
		return err
	}
	return b.run(func(handle C.uintptr_t) C.awz_status { return C.go_builder_set_info(handle, native) })
}

// SetBaseStyle sets the text style that all text starts from.
func (b *Builder) SetBaseStyle(style TextStyle) error {
	var blocks cBlocks
	defer blocks.free()
	native, err := style.native(&blocks)
	if err != nil {
		return err
	}
	return b.run(func(handle C.uintptr_t) C.awz_status { return C.go_builder_set_base_style(handle, native) })
}

func (o FontOptions) native() (*C.awz_font_options, error) {
	index, err := count(o.FaceIndex, "FaceIndex")
	if err != nil {
		return nil, err
	}
	native := &C.awz_font_options{}
	native.size = C.size_t(unsafe.Sizeof(*native))
	native.bold = cBool(o.Bold)
	native.italic = cBool(o.Italic)
	native.face_index = index
	return native, nil
}

// RegisterFont registers a TrueType or OpenType font from memory under a family name, for
// TextStyle.Font and Paragraph.SetFont. Register the bold and italic faces under the same family.
// The document embeds a subset of the font.
func (b *Builder) RegisterFont(family string, font []byte, options FontOptions) error {
	var blocks cBlocks
	defer blocks.free()
	name, err := blocks.required(family, false)
	if err != nil {
		return err
	}
	native, err := options.native()
	if err != nil {
		return err
	}
	data, length := blocks.bytes(font)
	return b.run(func(handle C.uintptr_t) C.awz_status {
		return C.go_builder_register_font(handle, name, data, length, native)
	})
}

// RegisterFontFile registers a TrueType or OpenType font from a file under a family name.
func (b *Builder) RegisterFontFile(family, path string, options FontOptions) error {
	var blocks cBlocks
	defer blocks.free()
	name, err := blocks.required(family, false)
	if err != nil {
		return err
	}
	file, err := blocks.required(path, false)
	if err != nil {
		return err
	}
	native, err := options.native()
	if err != nil {
		return err
	}
	return b.run(func(handle C.uintptr_t) C.awz_status {
		return C.go_builder_register_font_file(handle, name, file, native)
	})
}

// SetTagged turns the tags for screen readers (Tagged PDF) on or off.
func (b *Builder) SetTagged(tagged bool) error {
	return b.run(func(handle C.uintptr_t) C.awz_status { return C.go_builder_set_tagged(handle, cBool(tagged)) })
}

// SetTagCellParagraphs tags the text of each table cell as a paragraph inside the cell.
func (b *Builder) SetTagCellParagraphs(paragraphs bool) error {
	return b.run(func(handle C.uintptr_t) C.awz_status {
		return C.go_builder_set_tag_cell_paragraphs(handle, cBool(paragraphs))
	})
}

// SetConformance makes every save meet PDF/A, PDF/UA, PDF/X or a combination, as Document.Convert
// does. A save returns AWZ_ERROR_CONFORMANCE when the file still fails, unless ReportOnly is set.
// The standard fonts are not embedded, and PDF/A needs every font embedded: register fonts, or
// give a FallbackFont. ClearConformance turns it off.
func (b *Builder) SetConformance(options Conformance) error {
	native, err := newConformanceOptions(options)
	if err != nil {
		return err
	}
	defer native.free()
	return b.run(func(handle C.uintptr_t) C.awz_status { return C.go_builder_set_conformance(handle, &native.native) })
}

// ClearConformance turns SetConformance off: saves meet no standard.
func (b *Builder) ClearConformance() error {
	return b.run(func(handle C.uintptr_t) C.awz_status { return C.go_builder_set_conformance(handle, nil) })
}

// AddPage adds a run of pages. It starts on a new page. options may be nil for the paper size
// upright with the default margins.
func (b *Builder) AddPage(size PageSize, options *PageOptions) (*Page, error) {
	var native *C.awz_page_options
	if options != nil {
		native = &C.awz_page_options{}
		native.size = C.size_t(unsafe.Sizeof(*native))
		native.set = C.uint32_t(options.Set)
		native.width = C.double(options.Width)
		native.height = C.double(options.Height)
		native.landscape = cBool(options.Landscape)
		native.margin_top = C.double(options.MarginTop)
		native.margin_right = C.double(options.MarginRight)
		native.margin_bottom = C.double(options.MarginBottom)
		native.margin_left = C.double(options.MarginLeft)
	}
	page, err := node{builder: b}.child(func(h C.uintptr_t, out *C.uintptr_t) C.awz_status {
		return C.go_builder_add_page(h, C.awz_page_size(size), native, out)
	})
	if err != nil {
		return nil, err
	}
	return &Page{page}, nil
}

// PageCount lays the document out and returns the number of pages. A following Save without a
// change does not lay it out again.
func (b *Builder) PageCount() (int, error) {
	var pages C.int32_t
	if err := b.run(func(handle C.uintptr_t) C.awz_status { return C.go_builder_page_count(handle, &pages) }); err != nil {
		return 0, err
	}
	return int(pages), nil
}

// Save lays the document out and returns the PDF file. The builder stays open: change it and save
// it again. The same calls always give the same bytes.
func (b *Builder) Save() ([]byte, error) {
	var block *C.uint8_t
	var length C.size_t
	if err := b.run(func(handle C.uintptr_t) C.awz_status { return C.go_builder_save(handle, &block, &length) }); err != nil {
		return nil, err
	}
	return takeBytes(block, length), nil
}

// SaveFile lays the document out and writes the PDF file.
func (b *Builder) SaveFile(path string) error {
	return node{builder: b}.withText(path, false, func(h C.uintptr_t, text *C.char) C.awz_status {
		return C.go_builder_save_file(h, text)
	})
}

// ToDocument lays the document out and opens the result as a Document, to add form fields or to
// read it. Close the Document when you are done; the builder stays open.
func (b *Builder) ToDocument() (*Document, error) {
	d := &Document{}
	if err := b.run(func(handle C.uintptr_t) C.awz_status { return C.go_builder_to_document(handle, &d.handle) }); err != nil {
		return nil, err
	}
	return d, nil
}

// SetSize sets the size of the pages of the run in points.
func (p *Page) SetSize(width, height float64) error {
	return p.run(func(h C.uintptr_t) C.awz_status { return C.go_page_set_size(h, C.double(width), C.double(height)) })
}

// SetLandscape turns the pages of the run on their long side, or back.
func (p *Page) SetLandscape(landscape bool) error {
	return p.run(func(h C.uintptr_t) C.awz_status { return C.go_page_set_landscape(h, cBool(landscape)) })
}

// SetMargins sets the margins of the pages of the run in points.
func (p *Page) SetMargins(top, right, bottom, left float64) error {
	return p.run(func(h C.uintptr_t) C.awz_status {
		return C.go_page_set_margins(h, C.double(top), C.double(right), C.double(bottom), C.double(left))
	})
}

// Content returns the column that holds the content of the run.
func (p *Page) Content() (*Column, error) {
	return column(p.child(func(h C.uintptr_t, out *C.uintptr_t) C.awz_status { return C.go_page_content(h, out) }))
}

// Header returns the column at the top of every page of the run.
func (p *Page) Header() (*Column, error) {
	return column(p.child(func(h C.uintptr_t, out *C.uintptr_t) C.awz_status { return C.go_page_header(h, out) }))
}

// Footer returns the column at the bottom of every page of the run.
func (p *Page) Footer() (*Column, error) {
	return column(p.child(func(h C.uintptr_t, out *C.uintptr_t) C.awz_status { return C.go_page_footer(h, out) }))
}

func column(n node, err error) (*Column, error) {
	if err != nil {
		return nil, err
	}
	return &Column{n}, nil
}

func paragraph(n node, err error) (*Paragraph, error) {
	if err != nil {
		return nil, err
	}
	return &Paragraph{n}, nil
}

func image(n node, err error) (*Image, error) {
	if err != nil {
		return nil, err
	}
	return &Image{n}, nil
}

// SetAlign sets the horizontal alignment of a column. Its content takes it unless it has its own.
func (c *Column) SetAlign(align Align) error { return c.setAlign(align) }

// SetAlign sets the horizontal alignment of the paragraph.
func (p *Paragraph) SetAlign(align Align) error { return p.setAlign(align) }

// SetAlign sets the place of the image in its column.
func (i *Image) SetAlign(align Align) error { return i.setAlign(align) }

func (n node) setAlign(align Align) error {
	return n.run(func(h C.uintptr_t) C.awz_status { return C.go_elem_set_align(h, C.awz_align(align)) })
}

// SetMargins sets the left and right margins of the column in points. A negative value pulls it
// out. Every call replaces both; 0 means no margin.
func (c *Column) SetMargins(left, right float64) error { return c.setMargins(left, right) }

// SetMargins sets the left and right margins of the row in points. A negative value pulls it out.
func (r *Row) SetMargins(left, right float64) error { return r.setMargins(left, right) }

// SetMargins sets the left and right margins of the paragraph or heading in points, for an
// indented block. A negative value pulls it out. Every call replaces both; 0 means no margin.
func (p *Paragraph) SetMargins(left, right float64) error { return p.setMargins(left, right) }

// SetMargins sets the left and right margins of the image in points. A negative value pulls it out.
func (i *Image) SetMargins(left, right float64) error { return i.setMargins(left, right) }

// SetMargins sets the left and right margins of the table in points. A negative value pulls it out.
func (t *Table) SetMargins(left, right float64) error { return t.setMargins(left, right) }

// SetMargins sets the left and right margins of the list in points. A negative value pulls it out.
func (l *List) SetMargins(left, right float64) error { return l.setMargins(left, right) }

func (n node) setMargins(left, right float64) error {
	return n.run(func(h C.uintptr_t) C.awz_status { return C.go_elem_set_margins(h, C.double(left), C.double(right)) })
}

// SetPadding sets the padding of each side of the column in points. The column needs a box
// (SetBox) or must be the column of a table or row cell. It wins over the padding of the box.
func (c *Column) SetPadding(top, right, bottom, left float64) error {
	return c.run(func(h C.uintptr_t) C.awz_status {
		return C.go_column_set_padding(h, C.double(top), C.double(right), C.double(bottom), C.double(left))
	})
}

// AddColumn adds a column inside the column, for a box or a group that stays together.
func (c *Column) AddColumn() (*Column, error) {
	return column(c.child(func(h C.uintptr_t, out *C.uintptr_t) C.awz_status { return C.go_column_add_column(h, out) }))
}

// SetBox draws a box around the column: padding, background, frame and rounded corners.
func (c *Column) SetBox(options BoxOptions) error {
	var blocks cBlocks
	defer blocks.free()
	native := &C.awz_box_options{}
	native.size = C.size_t(unsafe.Sizeof(*native))
	native.set = C.uint32_t(options.Set)
	native.padding = C.double(options.Padding)
	native.stroke_width = C.double(options.StrokeWidth)
	native.radius = C.double(options.Radius)
	native.space_before = C.double(options.SpaceBefore)
	native.space_after = C.double(options.SpaceAfter)
	if err := blocks.texts([]textField{{options.Fill, &native.fill}, {options.Stroke, &native.stroke}}); err != nil {
		return err
	}
	return c.run(func(h C.uintptr_t) C.awz_status { return C.go_column_set_box(h, native) })
}

// SetKeepTogether keeps the column on one page when it fits on one.
func (c *Column) SetKeepTogether(keep bool) error {
	return c.run(func(h C.uintptr_t) C.awz_status { return C.go_column_set_keep_together(h, cBool(keep)) })
}

// AddColumns adds content that runs down count columns side by side (1 to 12) and continues on
// the next page, and returns the column of that content. options may be nil. A page break cannot
// go into it.
func (c *Column) AddColumns(count int, options *ColumnsOptions) (*Column, error) {
	if count < math.MinInt32 || count > math.MaxInt32 {
		return nil, invalidArgument("count is out of range")
	}
	var blocks cBlocks
	defer blocks.free()
	var native *C.awz_columns_options
	if options != nil {
		native = &C.awz_columns_options{}
		native.size = C.size_t(unsafe.Sizeof(*native))
		native.set = C.uint32_t(options.Set)
		native.gap = C.double(options.Gap)
		native.rule_width = C.double(options.RuleWidth)
		native.rule_style = C.awz_border_style(options.RuleStyle)
		if options.FillInOrder {
			native.fill_in_order = 1
		}
		if options.VerticalJustify {
			native.vertical_justify = 1
		}
		var err error
		if native.rule_color, err = blocks.text(options.RuleColor); err != nil {
			return nil, err
		}
	}
	n, err := c.child(func(h C.uintptr_t, out *C.uintptr_t) C.awz_status {
		return C.go_column_add_columns(h, C.int32_t(count), native, out)
	})
	if err != nil {
		return nil, err
	}
	return &Column{n}, nil
}

// AddRow adds a row, which puts columns side by side. options may be nil.
func (c *Column) AddRow(options *RowOptions) (*Row, error) {
	var blocks cBlocks
	defer blocks.free()
	var native *C.awz_row_options
	if options != nil {
		native = &C.awz_row_options{}
		native.size = C.size_t(unsafe.Sizeof(*native))
		native.set = C.uint32_t(options.Set)
		native.gap = C.double(options.Gap)
		var err error
		if native.tracks, err = blocks.text(options.Tracks); err != nil {
			return nil, err
		}
	}
	n, err := c.child(func(h C.uintptr_t, out *C.uintptr_t) C.awz_status { return C.go_column_add_row(h, native, out) })
	if err != nil {
		return nil, err
	}
	return &Row{n}, nil
}

// SetTracks sets the column widths of the row, as in AXT: points, percent, fr or auto.
func (r *Row) SetTracks(tracks string) error {
	return r.withText(tracks, false, func(h C.uintptr_t, text *C.char) C.awz_status { return C.go_row_set_tracks(h, text) })
}

// SetGap sets the space between the columns of the row, in points.
func (r *Row) SetGap(gap float64) error {
	return r.run(func(h C.uintptr_t) C.awz_status { return C.go_row_set_gap(h, C.double(gap)) })
}

// AddColumn adds a column to the row. options may be nil.
func (r *Row) AddColumn(options *CellOptions) (*Column, error) {
	var blocks cBlocks
	defer blocks.free()
	native, err := options.native(&blocks)
	if err != nil {
		return nil, err
	}
	return column(r.child(func(h C.uintptr_t, out *C.uintptr_t) C.awz_status { return C.go_row_add_column(h, native, out) }))
}

// SetCellWidth sets the width of the column of the column added last, in points; 0 for none. It
// applies to an auto or fr track and to a row without tracks; the widest width of a column counts,
// and a column that spans several tracks does not set one.
func (r *Row) SetCellWidth(width float64) error {
	return r.run(func(h C.uintptr_t) C.awz_status { return C.go_row_set_cell_width(h, C.double(width)) })
}

// AddText adds a paragraph. A line feed starts a new line. style may be nil; when the library
// refuses the style, it adds no paragraph.
func (c *Column) AddText(text string, style *TextStyle) (*Paragraph, error) {
	var blocks cBlocks
	defer blocks.free()
	value, err := blocks.required(text, false)
	if err != nil {
		return nil, err
	}
	native, err := style.native(&blocks)
	if err != nil {
		return nil, err
	}
	return paragraph(c.child(func(h C.uintptr_t, out *C.uintptr_t) C.awz_status {
		return C.go_column_add_text(h, value, native, out)
	}))
}

// AddHeading adds a heading of level 1 to 6. style may be nil.
func (c *Column) AddHeading(level int, text string, style *TextStyle) (*Paragraph, error) {
	number, err := count(level, "level")
	if err != nil {
		return nil, err
	}
	var blocks cBlocks
	defer blocks.free()
	value, err := blocks.required(text, false)
	if err != nil {
		return nil, err
	}
	native, err := style.native(&blocks)
	if err != nil {
		return nil, err
	}
	return paragraph(c.child(func(h C.uintptr_t, out *C.uintptr_t) C.awz_status {
		return C.go_column_add_heading(h, number, value, native, out)
	}))
}

// AddSpace adds empty space of a height in points.
func (c *Column) AddSpace(height float64) error {
	return c.run(func(h C.uintptr_t) C.awz_status { return C.go_column_add_space(h, C.double(height)) })
}

// AddPageBreak continues the run on a new page. It works in the content of a page only.
func (c *Column) AddPageBreak() error {
	return c.run(func(h C.uintptr_t) C.awz_status { return C.go_column_add_page_break(h) })
}

// AddPageBreakTo continues the run on a page of one side. With BreakToRight the content goes on
// a right-hand page, with an odd number. With BreakToLeft it goes on a left-hand page, with an
// even number. When the next page is on the other side, a blank page goes in before it. With
// suppressMasterContent, that blank page has no header, footer or layers. BreakToNext works as
// AddPageBreak. At the top of a page that is still empty, the break adds no page, unless that
// page is on the wrong side. A side other than these three is an error. A header, a footer, a
// cell, a box and a column that stays on one page cannot break: the call then returns an error
// and adds nothing.
func (c *Column) AddPageBreakTo(side BreakTo, suppressMasterContent bool) error {
	return c.run(func(h C.uintptr_t) C.awz_status {
		return C.go_column_add_page_break_to(h, C.awz_break_to(side), cBool(suppressMasterContent))
	})
}

// AddBlankPage adds a blank page on purpose. It always adds a page, also at the top of a page
// that is still empty. Content after it continues on the next page. With suppressMasterContent,
// the blank page has no header, footer or layers. A document may hold at most 10,000 blank
// pages. A header, a footer, a cell, a box and a column that stays on one page cannot break: the
// call then returns an error and adds nothing.
func (c *Column) AddBlankPage(suppressMasterContent bool) error {
	return c.run(func(h C.uintptr_t) C.awz_status {
		return C.go_column_add_blank_page(h, cBool(suppressMasterContent))
	})
}

// AddImage adds a PNG or JPEG image from memory. options may be nil.
func (c *Column) AddImage(data []byte, options *ImageOptions) (*Image, error) {
	var blocks cBlocks
	defer blocks.free()
	native, err := options.native(&blocks)
	if err != nil {
		return nil, err
	}
	bytes, length := blocks.bytes(data)
	return image(c.child(func(h C.uintptr_t, out *C.uintptr_t) C.awz_status {
		return C.go_column_add_image(h, bytes, length, native, out)
	}))
}

// AddImageFile adds a PNG or JPEG image from a file. options may be nil.
func (c *Column) AddImageFile(path string, options *ImageOptions) (*Image, error) {
	var blocks cBlocks
	defer blocks.free()
	file, err := blocks.required(path, false)
	if err != nil {
		return nil, err
	}
	native, err := options.native(&blocks)
	if err != nil {
		return nil, err
	}
	return image(c.child(func(h C.uintptr_t, out *C.uintptr_t) C.awz_status {
		return C.go_column_add_image_file(h, file, native, out)
	}))
}

// AddSVG adds an SVG drawing. It stays vector graphics. options may be nil.
func (c *Column) AddSVG(markup string, options *ImageOptions) (*Image, error) {
	var blocks cBlocks
	defer blocks.free()
	value, err := blocks.required(markup, false)
	if err != nil {
		return nil, err
	}
	native, err := options.native(&blocks)
	if err != nil {
		return nil, err
	}
	return image(c.child(func(h C.uintptr_t, out *C.uintptr_t) C.awz_status {
		return C.go_column_add_svg(h, value, native, out)
	}))
}

// AddTable adds a table with a number of columns. options may be nil.
func (c *Column) AddTable(columns int, options *TableOptions) (*Table, error) {
	number, err := count(columns, "columns")
	if err != nil {
		return nil, err
	}
	var blocks cBlocks
	defer blocks.free()
	var native *C.awz_table_options
	if options != nil {
		head, err := count(options.Head, "Head")
		if err != nil {
			return nil, err
		}
		foot, err := count(options.Foot, "Foot")
		if err != nil {
			return nil, err
		}
		native = &C.awz_table_options{}
		native.size = C.size_t(unsafe.Sizeof(*native))
		native.set = C.uint32_t(options.Set)
		native.lines = C.int32_t(options.Lines)
		native.line_width = C.double(options.LineWidth)
		native.padding_horizontal = C.double(options.PaddingHorizontal)
		native.padding_vertical = C.double(options.PaddingVertical)
		native.space_before = C.double(options.SpaceBefore)
		native.space_after = C.double(options.SpaceAfter)
		native.head = head
		native.foot = foot
		if err := blocks.texts([]textField{
			{options.Tracks, &native.tracks},
			{options.LineColor, &native.line_color},
			{options.Zebra, &native.zebra},
		}); err != nil {
			return nil, err
		}
		if options.ColumnAlign != nil {
			// The library reads one entry per column, so a shorter list would be read past its end.
			if len(options.ColumnAlign) != columns {
				return nil, invalidArgument("ColumnAlign needs one entry per column")
			}
			block, err := blocks.zeroed(uintptr(columns) * unsafe.Sizeof(C.awz_align(0)))
			if err != nil {
				return nil, err
			}
			aligns := unsafe.Slice((*C.awz_align)(block), columns)
			for i, align := range options.ColumnAlign {
				aligns[i] = C.awz_align(align)
			}
			native.column_align = (*C.awz_align)(block)
		}
	}
	n, err := c.child(func(h C.uintptr_t, out *C.uintptr_t) C.awz_status {
		return C.go_column_add_table(h, number, native, out)
	})
	if err != nil {
		return nil, err
	}
	return &Table{n}, nil
}

// AddList adds a list. options may be nil.
func (c *Column) AddList(style ListStyle, options *ListOptions) (*List, error) {
	var native *C.awz_list_options
	if options != nil {
		start, err := count(options.Start, "Start")
		if err != nil {
			return nil, err
		}
		native = &C.awz_list_options{}
		native.size = C.size_t(unsafe.Sizeof(*native))
		native.set = C.uint32_t(options.Set)
		native.start = start
		native.indent = C.double(options.Indent)
	}
	n, err := c.child(func(h C.uintptr_t, out *C.uintptr_t) C.awz_status {
		return C.go_column_add_list(h, C.awz_list_style(style), native, out)
	})
	if err != nil {
		return nil, err
	}
	return &List{n}, nil
}

// AddCanvas adds an area to draw on, as wide as the column and height points high. alt describes
// the drawing for screen readers in a tagged document; empty for none.
func (c *Column) AddCanvas(height float64, alt string) (*Canvas, error) {
	return c.addCanvas(height, alt, true)
}

// AddDecorativeCanvas adds an area to draw on that screen readers skip as decoration.
func (c *Column) AddDecorativeCanvas(height float64) (*Canvas, error) {
	return c.addCanvas(height, "", false)
}

func (c *Column) addCanvas(height float64, alt string, optional bool) (*Canvas, error) {
	var blocks cBlocks
	defer blocks.free()
	text, err := blocks.required(alt, optional)
	if err != nil {
		return nil, err
	}
	n, err := c.child(func(h C.uintptr_t, out *C.uintptr_t) C.awz_status {
		return C.go_column_add_canvas(h, C.double(height), text, out)
	})
	if err != nil {
		return nil, err
	}
	return &Canvas{n}, nil
}

// AddChart adds a chart as wide as the column. kind is "column", "stacked-column", "bar", "line",
// "area", "pie" or another kind the C interface lists. options may be nil.
func (c *Column) AddChart(kind string, height float64, options *ChartOptions) (*Chart, error) {
	var blocks cBlocks
	defer blocks.free()
	name, err := blocks.required(kind, false)
	if err != nil {
		return nil, err
	}
	var native *C.awz_chart_options
	if options != nil {
		native = &C.awz_chart_options{}
		native.size = C.size_t(unsafe.Sizeof(*native))
		native.set = C.uint32_t(options.Set)
		native.data_table = cBool(options.DataTable)
		native.value_min = C.double(options.ValueMin)
		native.value_max = C.double(options.ValueMax)
		if err := blocks.texts([]textField{{options.Title, &native.title}, {options.Alt, &native.alt}}); err != nil {
			return nil, err
		}
	}
	n, err := c.child(func(h C.uintptr_t, out *C.uintptr_t) C.awz_status {
		return C.go_column_add_chart(h, name, C.double(height), native, out)
	})
	if err != nil {
		return nil, err
	}
	return &Chart{n}, nil
}

// AddTOC adds a table of contents: the headings of the whole document with their page numbers.
// options may be nil.
func (c *Column) AddTOC(options *TOCOptions) error {
	var blocks cBlocks
	defer blocks.free()
	var native *C.awz_toc_options
	if options != nil {
		depth, err := count(options.Depth, "Depth")
		if err != nil {
			return err
		}
		native = &C.awz_toc_options{}
		native.size = C.size_t(unsafe.Sizeof(*native))
		native.set = C.uint32_t(options.Set)
		native.depth = depth
		native.leaders = cBool(options.Leaders)
		native.links = cBool(options.Links)
		if native.title, err = blocks.text(options.Title); err != nil {
			return err
		}
	}
	return c.run(func(h C.uintptr_t) C.awz_status { return C.go_column_add_toc(h, native) })
}

// SetStyle sets the style of the whole paragraph.
func (p *Paragraph) SetStyle(style TextStyle) error {
	var blocks cBlocks
	defer blocks.free()
	native, err := style.native(&blocks)
	if err != nil {
		return err
	}
	return p.run(func(h C.uintptr_t) C.awz_status { return C.go_text_set_style(h, native) })
}

// SetFont sets the font family: Helvetica, Times, Courier or a registered family.
func (p *Paragraph) SetFont(family string) error {
	return p.withText(family, false, func(h C.uintptr_t, text *C.char) C.awz_status { return C.go_text_set_font(h, text) })
}

// SetSize sets the font size in points.
func (p *Paragraph) SetSize(points float64) error {
	return p.run(func(h C.uintptr_t) C.awz_status { return C.go_text_set_size(h, C.double(points)) })
}

// SetBold turns bold on or off.
func (p *Paragraph) SetBold(bold bool) error {
	return p.run(func(h C.uintptr_t) C.awz_status { return C.go_text_set_bold(h, cBool(bold)) })
}

// SetItalic turns italic on or off.
func (p *Paragraph) SetItalic(italic bool) error {
	return p.run(func(h C.uintptr_t) C.awz_status { return C.go_text_set_italic(h, cBool(italic)) })
}

// SetColor sets the text colour as #RRGGBB.
func (p *Paragraph) SetColor(color string) error {
	return p.withText(color, false, func(h C.uintptr_t, text *C.char) C.awz_status { return C.go_text_set_color(h, text) })
}

// SetLineHeight sets the line height as a multiple of the font size.
func (p *Paragraph) SetLineHeight(multiple float64) error {
	return p.run(func(h C.uintptr_t) C.awz_status { return C.go_text_set_line_height(h, C.double(multiple)) })
}

// SetSpacing sets the space above and below the paragraph, in points.
func (p *Paragraph) SetSpacing(before, after float64) error {
	return p.run(func(h C.uintptr_t) C.awz_status {
		return C.go_text_set_spacing(h, C.double(before), C.double(after))
	})
}

// Append adds a piece of text to the paragraph. style may be nil for the style of the paragraph.
func (p *Paragraph) Append(text string, style *TextStyle) error {
	var blocks cBlocks
	defer blocks.free()
	value, err := blocks.required(text, false)
	if err != nil {
		return err
	}
	native, err := style.native(&blocks)
	if err != nil {
		return err
	}
	return p.run(func(h C.uintptr_t) C.awz_status { return C.go_text_append(h, value, native) })
}

// AppendPageNumber adds the number of the page the paragraph is on.
func (p *Paragraph) AppendPageNumber() error {
	return p.run(func(h C.uintptr_t) C.awz_status { return C.go_text_append_page_number(h) })
}

// AppendPageCount adds the number of pages of the document.
func (p *Paragraph) AppendPageCount() error {
	return p.run(func(h C.uintptr_t) C.awz_status { return C.go_text_append_page_count(h) })
}

// SetTracks sets the column widths, as in AXT: points, percent, fr or auto.
func (t *Table) SetTracks(tracks string) error {
	return t.withText(tracks, false, func(h C.uintptr_t, text *C.char) C.awz_status { return C.go_table_set_tracks(h, text) })
}

// SetHeadFoot sets the number of head rows, repeated on every page, and foot rows.
func (t *Table) SetHeadFoot(head, foot int) error {
	h32, err := count(head, "head")
	if err != nil {
		return err
	}
	f32, err := count(foot, "foot")
	if err != nil {
		return err
	}
	return t.run(func(h C.uintptr_t) C.awz_status { return C.go_table_set_head_foot(h, h32, f32) })
}

// SetColumnAlign sets the alignment of one column, from 0.
func (t *Table) SetColumnAlign(column int, align Align) error {
	index, err := count(column, "column")
	if err != nil {
		return err
	}
	return t.run(func(h C.uintptr_t) C.awz_status { return C.go_table_set_column_align(h, index, C.awz_align(align)) })
}

// SetLines sets the lines, their colour as #RRGGBB (empty for the default) and their width in
// points.
func (t *Table) SetLines(lines TableLines, color string, width float64) error {
	return t.withText(color, true, func(h C.uintptr_t, text *C.char) C.awz_status {
		return C.go_table_set_lines(h, C.int32_t(lines), text, C.double(width))
	})
}

// SetPadding sets the space inside each cell, in points.
func (t *Table) SetPadding(horizontal, vertical float64) error {
	return t.run(func(h C.uintptr_t) C.awz_status {
		return C.go_table_set_padding(h, C.double(horizontal), C.double(vertical))
	})
}

// SetZebra sets the background of every second body row as #RRGGBB; empty turns it off.
func (t *Table) SetZebra(color string) error {
	return t.withText(color, true, func(h C.uintptr_t, text *C.char) C.awz_status { return C.go_table_set_zebra(h, text) })
}

// SetSpacing sets the space above and below the table, in points.
func (t *Table) SetSpacing(before, after float64) error {
	return t.run(func(h C.uintptr_t) C.awz_status {
		return C.go_table_set_spacing(h, C.double(before), C.double(after))
	})
}

// AddCellText adds a cell with text, in the next free place.
func (t *Table) AddCellText(text string) error {
	return t.withText(text, false, func(h C.uintptr_t, value *C.char) C.awz_status { return C.go_table_add_cell_text(h, value) })
}

// AddCells adds a cell with text for each value, in order.
func (t *Table) AddCells(texts ...string) error {
	for _, text := range texts {
		if err := t.AddCellText(text); err != nil {
			return err
		}
	}
	return nil
}

// AddCellStyled adds a cell with text and options, such as a span or bold text.
func (t *Table) AddCellStyled(text string, options CellOptions) error {
	var blocks cBlocks
	defer blocks.free()
	value, err := blocks.required(text, false)
	if err != nil {
		return err
	}
	native, err := options.native(&blocks)
	if err != nil {
		return err
	}
	return t.run(func(h C.uintptr_t) C.awz_status { return C.go_table_add_cell_styled(h, value, native) })
}

// AddCell adds a cell and returns its column, for any content. options may be nil.
func (t *Table) AddCell(options *CellOptions) (*Column, error) {
	var blocks cBlocks
	defer blocks.free()
	native, err := options.native(&blocks)
	if err != nil {
		return nil, err
	}
	return column(t.child(func(h C.uintptr_t, out *C.uintptr_t) C.awz_status { return C.go_table_add_cell(h, native, out) }))
}

// EndRow ends the current row early; the next cell starts a new row.
func (t *Table) EndRow() error {
	return t.run(func(h C.uintptr_t) C.awz_status { return C.go_table_end_row(h) })
}

// SetRowMinHeight makes a row at least height points tall, padding included; 0 for none. The row
// is counted from 0 over the rows added so far, head and foot rows included. Taller content still
// grows the row.
func (t *Table) SetRowMinHeight(row int, height float64) error {
	index, err := count(row, "row")
	if err != nil {
		return err
	}
	return t.run(func(h C.uintptr_t) C.awz_status { return C.go_table_set_row_min_height(h, index, C.double(height)) })
}

// SetCellMinHeight makes the cell added last at least height points tall, padding included; 0 for
// none.
func (t *Table) SetCellMinHeight(height float64) error {
	return t.run(func(h C.uintptr_t) C.awz_status { return C.go_table_set_cell_min_height(h, C.double(height)) })
}

// SetCellWidth sets the width of the column of the cell added last, in points, padding included; 0
// for none. It applies to an auto or fr column and to a table without tracks; the widest width of a
// column counts, and a cell that spans several columns does not set one.
func (t *Table) SetCellWidth(width float64) error {
	return t.run(func(h C.uintptr_t) C.awz_status { return C.go_table_set_cell_width(h, C.double(width)) })
}

// SetStart sets the number of the first item of a numbered list.
func (l *List) SetStart(start int) error {
	number, err := count(start, "start")
	if err != nil {
		return err
	}
	return l.run(func(h C.uintptr_t) C.awz_status { return C.go_list_set_start(h, number) })
}

// SetIndent sets the space before the text of each item, in points.
func (l *List) SetIndent(indent float64) error {
	return l.run(func(h C.uintptr_t) C.awz_status { return C.go_list_set_indent(h, C.double(indent)) })
}

// AddItem adds an item with text. style may be nil.
func (l *List) AddItem(text string, style *TextStyle) (*Paragraph, error) {
	var blocks cBlocks
	defer blocks.free()
	value, err := blocks.required(text, false)
	if err != nil {
		return nil, err
	}
	native, err := style.native(&blocks)
	if err != nil {
		return nil, err
	}
	return paragraph(l.child(func(h C.uintptr_t, out *C.uintptr_t) C.awz_status {
		return C.go_list_add_item(h, value, native, out)
	}))
}

// AddItemColumn adds an item and returns its column, for any content.
func (l *List) AddItemColumn() (*Column, error) {
	return column(l.child(func(h C.uintptr_t, out *C.uintptr_t) C.awz_status { return C.go_list_add_item_column(h, out) }))
}

// MoveTo starts a new part of the path at a point.
func (c *Canvas) MoveTo(x, y float64) error {
	return c.run(func(h C.uintptr_t) C.awz_status { return C.go_canvas_move_to(h, C.double(x), C.double(y)) })
}

// LineTo adds a straight line from the current point to a point.
func (c *Canvas) LineTo(x, y float64) error {
	return c.run(func(h C.uintptr_t) C.awz_status { return C.go_canvas_line_to(h, C.double(x), C.double(y)) })
}

// CurveTo adds a cubic Bézier curve from the current point to (x, y), with two control points.
func (c *Canvas) CurveTo(x1, y1, x2, y2, x, y float64) error {
	return c.run(func(h C.uintptr_t) C.awz_status {
		return C.go_canvas_curve_to(h, C.double(x1), C.double(y1), C.double(x2), C.double(y2), C.double(x), C.double(y))
	})
}

// ClosePath closes the current part of the path with a straight line back to its start.
func (c *Canvas) ClosePath() error {
	return c.run(func(h C.uintptr_t) C.awz_status { return C.go_canvas_close_path(h) })
}

// AddRect adds a rectangle with corners of a radius to the path.
func (c *Canvas) AddRect(x, y, width, height, radius float64) error {
	return c.run(func(h C.uintptr_t) C.awz_status {
		return C.go_canvas_add_rect(h, C.double(x), C.double(y), C.double(width), C.double(height), C.double(radius))
	})
}

// AddEllipse adds an ellipse around a centre to the path.
func (c *Canvas) AddEllipse(cx, cy, rx, ry float64) error {
	return c.run(func(h C.uintptr_t) C.awz_status {
		return C.go_canvas_add_ellipse(h, C.double(cx), C.double(cy), C.double(rx), C.double(ry))
	})
}

// Paint paints the path built since the last paint. The next path call starts a new path.
func (c *Canvas) Paint(paint Paint) error {
	var blocks cBlocks
	defer blocks.free()
	native := &C.awz_paint{}
	native.size = C.size_t(unsafe.Sizeof(*native))
	native.set = C.uint32_t(paint.Set)
	native.gradient = C.awz_gradient(paint.Gradient)
	native.gradient_angle = C.double(paint.GradientAngle)
	native.stroke_width = C.double(paint.StrokeWidth)
	native.even_odd = cBool(paint.EvenOdd)
	native.opacity = C.double(paint.Opacity)
	if err := blocks.texts([]textField{
		{paint.Fill, &native.fill},
		{paint.FillTo, &native.fill_to},
		{paint.Stroke, &native.stroke},
	}); err != nil {
		return err
	}
	return c.run(func(h C.uintptr_t) C.awz_status { return C.go_canvas_paint(h, native) })
}

// AddCategory adds a category: a label on the category axis, or a slice of a pie.
func (c *Chart) AddCategory(label string) error {
	return c.withText(label, false, func(h C.uintptr_t, text *C.char) C.awz_status { return C.go_chart_add_category(h, text) })
}

// AddSeries adds a series with one value per category, in category order. color is #RRGGBB, or
// empty for the next colour of the palette.
func (c *Chart) AddSeries(name string, values []float64, color string) error {
	var blocks cBlocks
	defer blocks.free()
	label, err := blocks.required(name, false)
	if err != nil {
		return err
	}
	tint, err := blocks.text(color)
	if err != nil {
		return err
	}
	var data *C.double
	if len(values) > 0 {
		block, err := blocks.zeroed(uintptr(len(values)) * unsafe.Sizeof(C.double(0)))
		if err != nil {
			return err
		}
		copy(unsafe.Slice((*float64)(block), len(values)), values)
		data = (*C.double)(block)
	}
	return c.run(func(h C.uintptr_t) C.awz_status {
		return C.go_chart_add_series(h, label, data, C.size_t(len(values)), tint)
	})
}
