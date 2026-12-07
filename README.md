# IconSetViewerQt

A cross-platform desktop application for viewing Iconset libraries (*.set files).

## About

IconSetViewerQt is a tool for displaying and examining Iconset libraries (*.set files, which are actually ZIP archives with a different extension).

**Example "Evericons.set" – an iconset grouped by icon size, containing themed subsets:**
![Screenshot](images/image01.png)


**Example "With-Icons Skeuo" – all icons in one set:**
![Screenshot](images/image02.png)

## Features

- **Open Iconset libraries**: Load *.set files and display all icons in a grid.
- **View icon details**: Select an individual icon to view its properties and XML source.
- **Export**: Copy the XML source to the clipboard or save it as an SVG file.

## Technical Details

- **Backend**: Written in Go, responsible for opening and parsing *.set files. The code is robust against ZIP checksum errors.
- **Frontend**: Written in Qt6.
- **Communication**: The two parts communicate via JSON, using cgo as a bridge.

## Credits

- **Niels Lohmann** for "nlohmann/json"
- The creators of the **Iconset app** (@iconset.io)

## License

- see LICENSE.md


