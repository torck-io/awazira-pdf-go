package awazirapdf

/*
#include "awazira_pdf.h"
*/
import "C"

// StatusUnsupported is the Status of an *Error from a call that this platform or set-up cannot
// serve, such as SetTextShaper(TextShaperHarfBuzz) without the HarfBuzz library.
const StatusUnsupported = int(C.AWZ_ERROR_UNSUPPORTED)

// TextShaper is the shaper that turns the text of embedded fonts into glyphs.
type TextShaper int

// The text shapers.
const (
	// TextShaperManaged is the managed shaper: Latin, Greek, Cyrillic, Hebrew, Arabic, Thai and
	// Lao. It is the default.
	TextShaperManaged TextShaper = C.AWZ_TEXT_SHAPER_MANAGED
	// TextShaperHarfBuzz is HarfBuzz: Devanagari and the other Indic scripts, Khmer, Myanmar,
	// Tibetan and all other complex scripts. It needs the HarfBuzz library (libHarfBuzzSharp) next
	// to the library.
	TextShaperHarfBuzz TextShaper = C.AWZ_TEXT_SHAPER_HARFBUZZ
)

// SetTextShaper chooses the text shaper for the text of embedded fonts in the whole process.
//
// TextShaperHarfBuzz shapes Devanagari and the other complex scripts. It needs the HarfBuzz
// library (libHarfBuzzSharp) in the folder of the Awazira.PDF library, and fails with
// StatusUnsupported when it cannot be loaded; the shaper in use then stays. The shaper applies to
// the @font-face fonts of templates parsed after the call. Call it once at start-up.
func SetTextShaper(shaper TextShaper) error {
	if err := checkAbi(); err != nil {
		return err
	}
	return call(func() C.awz_status { return C.awz_text_shaper_set(C.awz_text_shaper(shaper)) })
}

// CurrentTextShaper returns the text shaper in use: TextShaperManaged until SetTextShaper chose
// another.
func CurrentTextShaper() (TextShaper, error) {
	if err := checkAbi(); err != nil {
		return TextShaperManaged, err
	}
	return TextShaper(C.awz_text_shaper_get()), nil
}

// TextShaperAvailable tells whether SetTextShaper would accept the shaper; for
// TextShaperHarfBuzz, whether the HarfBuzz library loads.
func TextShaperAvailable(shaper TextShaper) (bool, error) {
	if err := checkAbi(); err != nil {
		return false, err
	}
	return C.awz_text_shaper_available(C.awz_text_shaper(shaper)) != 0, nil
}
