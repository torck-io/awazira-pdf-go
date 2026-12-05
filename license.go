package awazirapdf

/*
#include <stdlib.h>
#include "awazira_pdf.h"
*/
import "C"

import (
	"errors"
)

// StatusLicense is the Status of an *Error from a locked feature called without a licence that
// enables it. The message says why and how to provide one.
const StatusLicense = int(C.AWZ_ERROR_LICENSE)

// RegisterLicense registers the Awazira.PDF licence and returns the licence in use, as
// LicenseStatus does. licence is the licence file: its bytes, its text, or the same as one Base64
// line. Call it before the first licensed call; a later call replaces the licence.
//
// A rejected licence is not an error: the status says "valid":false and gives the problem, and
// locked calls fail with StatusLicense. Without a registered licence the library reads
// AWAZIRA_PDF_LICENSE and AWAZIRA_PDF_LICENSE_FILE.
func RegisterLicense(licence []byte) (string, error) {
	if err := checkAbi(); err != nil {
		return "", err
	}
	// C.CBytes of no bytes still gives a valid block, so an empty licence is rejected like any other.
	block := C.CBytes(licence)
	defer C.free(block)
	err := call(func() C.awz_status { return C.awz_license_register((*C.uint8_t)(block), C.size_t(len(licence))) })
	var failure *Error
	if err != nil && !(errors.As(err, &failure) && failure.Status == StatusLicense) {
		return "", err
	}
	return LicenseStatus()
}

// LicenseStatus returns the licence in use as JSON, with the keys valid, kind, source, id,
// fingerprint, licensee, project, features, app_id, app_identities, delivered_releases,
// updates_until, valid_from, valid_until, problem and summary. kind is none, commercial, trial, developer, open-source,
// small-company or research. Use it for a health check.
// preview_entitlements and preview_series list the entries of a prerelease licence;
// prerelease_build, build_preview_entitlement, build_preview_series and
// build_preview_security_until describe a prerelease build (null in a stable build).
func LicenseStatus() (string, error) {
	if err := checkAbi(); err != nil {
		return "", err
	}
	var json *C.char
	var length C.size_t
	if err := call(func() C.awz_status { return C.awz_license_status(&json, &length) }); err != nil {
		return "", err
	}
	return takeText(json, length), nil
}

// RegisterAppID states the app id of this application, for an OEM licence, and returns the
// licence in use as JSON, with the keys of LicenseStatus.
//
// An OEM licence works only in a process that states the app id it names, whatever the source of
// the licence; a licence without an app id ignores it. appID is the app id exactly as the licence
// names it: the comparison is case-sensitive. Call it once at startup, before or after
// RegisterLicense. One process serves one app id: the same app id again does nothing, and an empty
// or white-space appID, or another app id, fails with AWZ_ERROR_INVALID_ARGUMENT.
func RegisterAppID(appID string) (string, error) {
	if err := checkAbi(); err != nil {
		return "", err
	}
	id, err := cString(appID)
	if err != nil {
		return "", err
	}
	defer free(id)
	var json *C.char
	var length C.size_t
	if err := call(func() C.awz_status {
		return C.awz_license_register_app_id(id, &json, &length)
	}); err != nil {
		return "", err
	}
	return takeText(json, length), nil
}

// ImportReplacementLicense imports a replacement licence file for the app id of this application,
// and returns the imported licence as JSON, with the keys of LicenseStatus.
//
// Use it when the licence file of your product is embedded and must change without a new build.
// appID is the app id of this application, exactly as the licence names it; the process uses it
// from now on. licence is the replacement licence file: its bytes, or its text, or the same as one
// Base64 line. The file is stored only when it is valid for this release, names the same app id
// and takes the place of the licence in use. A rejected file is not an error: the JSON gives the
// problem, and nothing is stored. An empty or white-space appID, or another app id than the
// process uses already, fails with AWZ_ERROR_INVALID_ARGUMENT.
func ImportReplacementLicense(appID string, licence []byte) (string, error) {
	if err := checkAbi(); err != nil {
		return "", err
	}
	id, err := cString(appID)
	if err != nil {
		return "", err
	}
	defer free(id)
	block := C.CBytes(licence)
	defer C.free(block)
	var json *C.char
	var length C.size_t
	if err := call(func() C.awz_status {
		return C.awz_license_import_replacement(id, (*C.uint8_t)(block), C.size_t(len(licence)), &json, &length)
	}); err != nil {
		return "", err
	}
	return takeText(json, length), nil
}
