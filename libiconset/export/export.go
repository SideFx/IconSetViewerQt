/////////////////////////////////////////////////////////////////////////////
// Name:        export.go
// Purpose:     Export library functions
// Author:      Jan Buchholz
// Created:     2026-11-27
// Last update: 2026-11-28
/////////////////////////////////////////////////////////////////////////////

package main

/*
#include <stdlib.h>
#include <stdbool.h>
*/
import "C"
import (
	"LibIconSet/api"
	"encoding/json/v2"
	"unsafe"
)

//export ImportIconSet
func ImportIconSet(path *C.char) *C.char {
	gPath := C.GoString(path)
	svglib := api.ConvertIconSet(gPath)
	return C.CString(jsonReturnResult(svglib))
}

//export FreeString
func FreeString(str *C.char) {
	C.free(unsafe.Pointer(str))
}

func jsonReturnResult(result any) string {
	jsonBytes, _ := json.Marshal(result)
	return string(jsonBytes)
}

func main() {}
