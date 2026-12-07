/////////////////////////////////////////////////////////////////////////////
// Name:        constants.h
// Purpose:     Constants
// Author:      Jan Buchholz
// Created:     2026-12-01
// Changed:     2026-12-07
/////////////////////////////////////////////////////////////////////////////

#pragma once

#include <QString>

#define APP_NAME "IconSetViewerQt"
#define APP_FOLDER "IconSetViewerQt"
#define SET_COMPANY "org.jan.buchholz"
#define SET_WGEOMETRY "mainwindow/geometry"
#define SET_WSTATE "mainwindow/windowState"
#define SET_SASH_STATE "mainwindow/sash_state"
#define SET_LASTFOLDER "file/lastfolder"

inline const QString APP_VERSION = "1.0";

int constexpr DEF_TB_ICONSIZE = 24;
int constexpr DEF_TB_HEIGHT = 30;
int constexpr DEF_GRIDSIZE = 64;
int constexpr DEF_ICONS_PER_ROW = 10;

int constexpr DEF_MESSAGE_DURATION = 5000;

#if defined(Q_OS_MACOS)
int constexpr DEF_POINTSIZE = 15;
#else
int constexpr DEF_POINTSIZE = 12;
#endif
