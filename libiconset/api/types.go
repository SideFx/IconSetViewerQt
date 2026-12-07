/////////////////////////////////////////////////////////////////////////////
// Name:        types.go
// Purpose:     Go structs
// Author:      Jan Buchholz
// Created:     2026-11-27
// Last update: 2026-11-28
/////////////////////////////////////////////////////////////////////////////

package api

type Icon struct {
	File   string   `json:"file"`
	Height *int64   `json:"height"`
	Tags   []string `json:"tags"`
	Width  *int64   `json:"width"`
}
type IconSet struct {
	Designer string    `json:"designer"`
	Id       string    `json:"id"`
	Name     string    `json:"name"`
	Type     string    `json:"type"`
	Version  string    `json:"version"`
	Icons    []Icon    `json:"icons"`
	Sets     []IconSet `json:"sets"`
}
type SVGIconSet struct {
	Designer string `json:"designer"`
	Id       string `json:"id"`
	Name     string `json:"name"`
	Type     string `json:"type"`
	Version  string `json:"version"`
	Icons    []struct {
		File   string   `json:"file"`
		Height *int64   `json:"height"`
		Tags   []string `json:"tags"`
		Width  *int64   `json:"width"`
		Data   []byte   `json:"data"`
	} `json:"icons"`
	Sets []SVGIconSet `json:"sets"`
}
type MessageStruct struct {
	Code    int    `json:"code"`
	Message string `json:"message"`
	Error   string `json:"error"`
}
type SVGIconLibrary struct {
	Signature  string        `json:"signature"`
	TotalIcons int           `json:"total_icons"`
	Message    MessageStruct `json:"message"`
	SVGIconSet SVGIconSet    `json:"svg_icon_set"`
}
type IconSetEx struct {
	JsonData []byte
	Icons    map[string][]byte
}
type IconCount struct {
	TotalIcons  int
	NoDataIcons int
}
