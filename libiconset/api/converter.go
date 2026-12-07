/////////////////////////////////////////////////////////////////////////////
// Name:        converter.go
// Purpose:     Open and convert iconset
// Author:      Jan Buchholz
// Created:     2026-11-27
// Last update: 2026-11-28
/////////////////////////////////////////////////////////////////////////////

package api

import (
	"archive/zip"
	"compress/flate"
	"encoding/json/v2"
	"errors"
	"io"
	"path"
	"path/filepath"
	"strings"
)

func ConvertIconSet(path string) SVGIconLibrary {
	var svglib = SVGIconLibrary{Signature: SIGNATURE}
	var count = IconCount{0, 0}
	extract := IconSetEx{
		Icons: make(map[string][]byte),
	}
	zipFile, err := zip.OpenReader(path)
	if err != nil {
		svglib.Message = ZipOpenError
		svglib.Message.Error = err.Error()
		return svglib
	}
	defer func(zipFile *zip.ReadCloser) {
		_ = zipFile.Close()
	}(zipFile)
	for _, file := range zipFile.File {
		if file.FileInfo().IsDir() {
			continue
		}
		content, err := readZipEntry(file)
		if err != nil {
			svglib.Message = ZipReadError
			svglib.Message.Error = err.Error()
			strings.Replace(svglib.Message.Message, "&1", file.Name, -1)
			return svglib
		}
		cleanName := filepath.ToSlash(file.Name)
		if strings.HasSuffix(strings.ToUpper(cleanName), "/"+JSONDICT) ||
			strings.EqualFold(cleanName, JSONDICT) {
			extract.JsonData = content
		} else if filepath.Ext(strings.ToUpper(cleanName)) == SVGEXT {
			extract.Icons[cleanName] = content
		}
	}
	err = json.Unmarshal(extract.JsonData, &svglib.SVGIconSet)
	if err != nil {
		svglib.Message = JsonError
		svglib.Message.Error = err.Error()
		return svglib
	}
	insertIcons(&svglib.SVGIconSet, &extract, &count)
	svglib.TotalIcons = count.TotalIcons
	if count.NoDataIcons == 0 && count.TotalIcons > 0 {
		svglib.Message = NoError
	} else if count.TotalIcons == 0 {
		svglib.Message = NoDataError
	} else {
		svglib.Message = SVGDataMissingError
	}
	return svglib
}

func readZipEntry(file *zip.File) ([]byte, error) {
	f, err := file.Open()
	if err != nil {
		return nil, err
	}
	defer func(f io.ReadCloser) {
		_ = f.Close()
	}(f)
	content, err := io.ReadAll(f)
	if err == nil {
		return content, nil
	}
	if errors.Is(err, zip.ErrChecksum) {
		raw, rawErr := file.OpenRaw()
		if rawErr != nil {
			return nil, err
		}
		if file.Method == zip.Deflate {
			fr := flate.NewReader(raw)
			defer func(fr io.ReadCloser) {
				_ = fr.Close()
			}(fr)
			fData, fErr := io.ReadAll(fr)
			if fErr == nil {
				return fData, nil
			}
		}
		if file.Method == zip.Store {
			fData, fErr := io.ReadAll(raw)
			if fErr == nil {
				return fData, nil
			}
		}
	}
	return nil, err
}

func insertIcons(svg *SVGIconSet, extract *IconSetEx, count *IconCount) {
	var i int
	n := 0
	for i = range svg.Icons {
		p := path.Join(svg.Id, svg.Icons[i].File)
		data, ok := extract.Icons[p]
		if !ok || len(data) == 0 {
			count.NoDataIcons++
			continue
		}
		count.TotalIcons++
		svg.Icons[i].Data = data
		svg.Icons[n] = svg.Icons[i]
		n++
	}
	clear(svg.Icons[n:])
	svg.Icons = svg.Icons[:n]
	for i = range svg.Sets {
		insertIcons(&svg.Sets[i], extract, count)
	}
}
