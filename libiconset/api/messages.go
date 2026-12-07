/////////////////////////////////////////////////////////////////////////////
// Name:        messages.go
// Purpose:     Message structs
// Author:      Jan Buchholz
// Created:     2026-11-27
// Last update: 2026-11-28
/////////////////////////////////////////////////////////////////////////////

package api

const NoErrorConst = 0

var (
	NoError = MessageStruct{NoErrorConst,
		"OK.", ""}
	ZipOpenError = MessageStruct{NoErrorConst + 1,
		"Zip open error.", ""}
	ZipReadError = MessageStruct{NoErrorConst + 2,
		"Error reading file &1 from Zip.", ""}
	JsonError = MessageStruct{NoErrorConst + 3,
		"Error parsing imageset.json.", ""}
	SVGDataMissingError = MessageStruct{NoErrorConst + 4,
		"Not all SVG data could be retrieved from the Iconset.", ""}
	NoDataError = MessageStruct{NoErrorConst + 5,
		"No SVG data could be retrieved from the Iconset.", ""}
)
