package awazirapdf

import (
	"fmt"
	"os"
	"runtime"
)

// invariantVariable switches the .NET runtime in the library to the invariant culture.
const invariantVariable = "DOTNET_SYSTEM_GLOBALIZATION_INVARIANT"

// predefinedCulturesVariable is set to 0 next to invariantVariable, so a culture name such as
// de-DE still works and formats like the invariant culture.
const predefinedCulturesVariable = "DOTNET_SYSTEM_GLOBALIZATION_PREDEFINED_CULTURES_ONLY"

// icuNames are the names the .NET runtime looks for ICU under on Linux, newest first.
var icuNames = func() []string {
	names := []string{"libicuuc.so"}
	for major := 100; major >= 50; major-- {
		names = append(names, fmt.Sprintf("libicuuc.so.%d", major))
	}
	return names
}()

// Without ICU, the .NET runtime in the library ends the process the first time it needs culture
// data. Package initialisation runs before any call into the library, so the check runs here,
// once. os.Setenv reaches the C environment through cgo, and that is not safe while other threads
// read it. Package init normally runs before such threads start; a program that starts C threads
// earlier should set the variables itself.
func init() {
	prepareGlobalization(runtime.GOOS, os.LookupEnv, os.Setenv, icuFound)
}

// prepareGlobalization sets DOTNET_SYSTEM_GLOBALIZATION_INVARIANT=1 on Linux when no ICU library
// is found and the host has not set the variable. It also sets
// DOTNET_SYSTEM_GLOBALIZATION_PREDEFINED_CULTURES_ONLY=0 when that is unset. It reports whether it
// set the variables.
func prepareGlobalization(goos string, lookup func(string) (string, bool), set func(string, string) error, found func([]string) bool) bool {
	if goos != "linux" {
		return false
	}
	if _, ok := lookup(invariantVariable); ok || found(icuNames) {
		return false
	}
	if set(invariantVariable, "1") != nil {
		return false
	}
	if _, ok := lookup(predefinedCulturesVariable); !ok {
		_ = set(predefinedCulturesVariable, "0")
	}
	return true
}
