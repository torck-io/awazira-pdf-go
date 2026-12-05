//go:build !linux

package awazirapdf

// icuFound is only needed on Linux: Windows and macOS have ICU as part of the system.
func icuFound([]string) bool { return true }
