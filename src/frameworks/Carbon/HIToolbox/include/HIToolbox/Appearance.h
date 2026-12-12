/*
 This file is part of Darling.

 Copyright (C) 2026 Darling Developers

 Darling is free software: you can redistribute it and/or modify
 it under the terms of the GNU General Public License as published by
 the Free Software Foundation, either version 3 of the License, or
 (at your option) any later version.

 Darling is distributed in the hope that it will be useful,
 but WITHOUT ANY WARRANTY; without even the implied warranty of
 MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 GNU General Public License for more details.

 You should have received a copy of the GNU General Public License
 along with Darling.  If not, see <http://www.gnu.org/licenses/>.
*/

#ifndef _HITOOLBOX_APPEARANCE_H_
#define _HITOOLBOX_APPEARANCE_H_

#include <CoreServices/CoreServices.h>
#include <CoreGraphics/CoreGraphics.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef enum ThemeBrush : SInt16 {
   kThemeBrushDialogBackgroundActive = 1,
   kThemeBrushDialogBackgroundInactive = 2,
   kThemeBrushAlertBackgroundActive = 3,
   kThemeBrushAlertBackgroundInactive = 4,
   kThemeBrushModelessDialogBackgroundActive = 5,
   kThemeBrushModelessDialogBackgroundInactive = 6,
   kThemeBrushUtilityWindowBackgroundActive = 7,
   kThemeBrushUtilityWindowBackgroundInactive = 8,
   kThemeBrushListViewSortColumnBackground = 9,
   kThemeBrushListViewBackground = 10,
   kThemeBrushIconLabelBackground = 11,
   kThemeBrushListViewSeparator = 12,
   kThemeBrushChasingArrows = 13,
   kThemeBrushDragHilite = 14,
   kThemeBrushDocumentWindowBackground = 15,
   kThemeBrushFinderWindowBackground = 16,
   kThemeBrushScrollBarDelimiterActive = 17,
   kThemeBrushScrollBarDelimiterInactive = 18,
   kThemeBrushFocusHighlight = 19,
   kThemeBrushPopupArrowActive = 20,
   kThemeBrushPopupArrowPressed = 21,
   kThemeBrushPopupArrowInactive = 22,
   kThemeBrushAppleGuideCoachmark = 23,
   kThemeBrushIconLabelBackgroundSelected = 24,
   kThemeBrushStaticAreaFill = 25,
   kThemeBrushActiveAreaFill = 26,
   kThemeBrushButtonFrameActive = 27,
   kThemeBrushButtonFrameInactive = 28,
   kThemeBrushButtonFaceActive = 29,
   kThemeBrushButtonFaceInactive = 30,
   kThemeBrushButtonFacePressed = 31,
   kThemeBrushButtonActiveDarkShadow = 32,
   kThemeBrushButtonActiveDarkHighlight = 33,
   kThemeBrushButtonActiveLightShadow = 34,
   kThemeBrushButtonActiveLightHighlight = 35,
   kThemeBrushButtonInactiveDarkShadow = 36,
   kThemeBrushButtonInactiveDarkHighlight = 37,
   kThemeBrushButtonInactiveLightShadow = 38,
   kThemeBrushButtonInactiveLightHighlight = 39,
   kThemeBrushButtonPressedDarkShadow = 40,
   kThemeBrushButtonPressedDarkHighlight = 41,
   kThemeBrushButtonPressedLightShadow = 42,
   kThemeBrushButtonPressedLightHighlight = 43,
   kThemeBrushBevelActiveLight = 44,
   kThemeBrushBevelActiveDark = 45,
   kThemeBrushBevelInactiveLight = 46,
   kThemeBrushBevelInactiveDark = 47,
   kThemeBrushNotificationWindowBackground = 48,
   kThemeBrushMovableModalBackground = 49,
   kThemeBrushSheetBackgroundOpaque = 50,
   kThemeBrushDrawerBackground = 51,
   kThemeBrushToolbarBackground = 52,
   kThemeBrushSheetBackgroundTransparent = 53,
   kThemeBrushMenuBackground = 54,
   kThemeBrushMenuBackgroundSelected = 55,
   kThemeBrushListViewOddRowBackground = 56,
   kThemeBrushListViewEvenRowBackground = 57,
   kThemeBrushListViewColumnDivider = 58,
   kThemeBrushSheetBackground = kThemeBrushSheetBackgroundOpaque,
   kThemeBrushBlack = -1,
   kThemeBrushWhite = -2,
   kThemeBrushPrimaryHighlightColor = -3,
   kThemeBrushSecondaryHighlightColor = -4,
   kThemeBrushAlternatePrimaryHighlightColor = -5
} ThemeBrush;

typedef enum ThemeButtonKind : UInt16 {
   kThemePushButton = 0,
   kThemeCheckBox = 1,
   kThemeRadioButton = 2,
   kThemeBevelButton = 3,
   kThemeArrowButton = 4,
   kThemePopupButton = 5,
   kThemeDisclosureTriangle = 6,
   kThemeIncDecButton = 7,
   kThemeBevelButtonSmall = 8,
   kThemeBevelButtonMedium = 3,
   kThemeBevelButtonLarge = 9,
   kThemeListHeaderButton = 10,
   kThemeRoundButton = 11,
   kThemeRoundButtonLarge = 12,
   kThemeCheckBoxSmall = 13,
   kThemeRadioButtonSmall = 14,
   kThemeRoundedBevelButton = 15,
   kThemeComboBox = 16,
   kThemeComboBoxSmall = 17,
   kThemeComboBoxLarge = 18,
   kThemePopUpButton = 19,
   kThemePushButtonSmall = 20,
   kThemePushButtonNormal = 21,
   kThemePushButtonTextured = 22,
   kThemePushButtonTexturedSmall = 23,
   kThemePushButtonMini = 24,
   kThemePopupButtonNormal = 25,
   kThemePopupButtonSmall = 26,
   kThemePopupButtonMini = 27,
   kThemeArrowButtonSmall = 28,
   kThemeArrowButtonMini = 29,
   kThemeIncDecButtonSmall = 30,
   kThemeIncDecButtonMini = 31,
   kThemeCheckBoxMini = 32,
   kThemeRadioButtonMini = 33,
   kThemeRoundButtonHelp = 34,
   kThemeBevelButtonInset = 35,
   kThemeComboBoxMini = 36
} ThemeButtonKind;

// The overall look of the theme.
enum {
   kThemeAppearanceAquaBlue = 1,
   kThemeAppearanceAquaGraphite = 2
};

#pragma pack(pop)

typedef enum ThemeButtonValue : UInt16 {
   kThemeButtonOff = 0,
   kThemeButtonOn = 1,
   kThemeButtonMixed = 2,
   kThemeDisclosureRight = 0,
   kThemeDisclosureDown = 1,
   kThemeDisclosureLeft = 2
} ThemeButtonValue;

typedef enum ThemeButtonAdornment : UInt16 {
   kThemeAdornmentNone = 0,
   kThemeAdornmentDefault = (1 << 0),
   kThemeAdornmentFocus = (1 << 2),
   kThemeAdornmentRightToLeft = (1 << 4),
   kThemeAdornmentDrawIndicatorOnly = (1 << 5),
   kThemeAdornmentHeaderButtonLeftNeighborSelected = (1 << 6),
   kThemeAdornmentHeaderButtonRightNeighborSelected = (1 << 7),
   kThemeAdornmentHeaderButtonSortUp = (1 << 8),
   kThemeAdornmentHeaderMenuButton = (1 << 9),
   kThemeAdornmentHeaderButtonNoShadow = (1 << 10),
   kThemeAdornmentHeaderButtonShadowOnly = (1 << 11),
   kThemeAdornmentHeaderButtonNoSortArrow = (1 << 12),
   kThemeAdornmentArrowLeftArrow = (1 << 6),
   kThemeAdornmentArrowDownArrow = (1 << 7),
   kThemeAdornmentArrowDoubleArrow = (1 << 8),
   kThemeAdornmentArrowUpArrow = (1 << 9),
   kThemeAdornmentArrowRightArrow = (1 << 10),

   // Legacy Constants
   kThemeAdornmentNoShadow = kThemeAdornmentHeaderButtonNoShadow,
   kThemeAdornmentShadowOnly = kThemeAdornmentHeaderButtonShadowOnly
} ThemeButtonAdornment;

// The kinds of track a theme draws (a scroll bar, a slider, a progress bar), how it is
// enabled, which part of it is pressed, and how it is drawn. HIThemeTrackDrawInfo carries
// all four. The drawing code keys on the names; the numbers are the ordering of the
// Appearance.h layout and are not yet pinned against macOS by a test.
typedef UInt16 ThemeTrackKind;
enum {
   kThemeProgressBarLarge = 0,
   kThemeProgressBarMedium = 1,
   kThemeProgressBarSmall = 2,
   kThemeProgressBarMini = 3,
   kThemeSliderLarge = 4,
   kThemeSliderMedium = 5,
   kThemeSliderSmall = 6,
   kThemeSliderMini = 7,
   kThemeScrollBarLarge = 8,
   kThemeScrollBarMedium = 9,
   kThemeScrollBarSmall = 10,
   kThemeScrollBarMini = 11,
   kThemeIndeterminateBarMedium = 12,
   kThemeIndeterminateBarLarge = 13,
   kThemeRelevanceBar = 14
};

typedef UInt16 ThemeTrackEnableState;
enum {
   kThemeTrackDisabled = 0,
   kThemeTrackActive = 1,
   kThemeTrackNothingToScroll = 2,
   kThemeTrackInactive = 3
};

typedef UInt16 ThemeTrackPressState;
enum {
   kThemeNoArrowPressed = 0,
   kThemeLeftOutsideArrowPressed = (1 << 0),
   kThemeLeftInsideArrowPressed = (1 << 1),
   kThemeLeftTrackPressed = (1 << 2),
   kThemeThumbPressed = (1 << 3),
   kThemeRightTrackPressed = (1 << 4),
   kThemeRightInsideArrowPressed = (1 << 5),
   kThemeRightOutsideArrowPressed = (1 << 6),
   kThemeTopOutsideArrowPressed = (1 << 7),
   kThemeTopInsideArrowPressed = (1 << 8),
   kThemeTopTrackPressed = (1 << 9),
   kThemeBottomTrackPressed = (1 << 10),
   kThemeBottomInsideArrowPressed = (1 << 11),
   kThemeBottomOutsideArrowPressed = (1 << 12)
};

typedef UInt16 ThemeTrackAttributes;
enum {
   kThemeTrackShowThumb = (1 << 0),
   kThemeTrackThumbRgnIsNotGhost = (1 << 1),
   kThemeTrackHasFocus = (1 << 2),
   kThemeTrackHorizontal = (1 << 3),
   kThemeTrackRightToLeft = (1 << 4),
   kThemeTrackNoScrollBarArrows = (1 << 5)
};

// Which way a slider thumb points.
enum {
   kThemeThumbPlain = 0,
   kThemeThumbUpward = 1,
   kThemeThumbDownward = 2
};

// How a theme draws a control: the state it is drawn in.
typedef UInt16 ThemeDrawState;
enum {
   kThemeStateActive = 0,
   kThemeStateInactive = 1,
   kThemeStatePressed = 2,
   kThemeStatePressedUp = 4,
   kThemeStatePressedDown = 5,
   kThemeStateRollover = 6,
   kThemeStateUnavailable = 7,
   kThemeStateUnavailableInactive = 8
};

// The part of a track that is currently pressed, and how far it is scrolled; a slider's
// direction; a progress bar's animation phase. The fields are the ones HIThemeTrackDrawInfo
// and the control code pass around.
typedef struct ScrollBarTrackInfo {
   ThemeTrackPressState  pressState;
   CGFloat               viewsize;
} ScrollBarTrackInfo;
typedef struct SliderTrackInfo {
   ThemeTrackPressState  pressState;
   SInt16                thumbDir;
} SliderTrackInfo;
typedef struct ProgressTrackInfo {
   Boolean               phase;
} ProgressTrackInfo;

// The parts of a window and a menu a theme draws, and the style of a tab.
typedef UInt16 ThemeWindowType;
enum {
   kThemeDocumentWindow = 0,
   kThemeUtilityWindow = 1,
   kThemeModelessDialog = 2,
   kThemeMovableAlertWindow = 3,
   kThemeAlertWindow = 4,
   kThemeModalDialog = 5,
   kThemeSheetWindow = 6,
   kThemeToolbarWindow = 7,
   kThemeOverlayWindow = 8,
   kThemeDrawerWindow = 9,
   kThemeMovableDialogWindow = 10,
   kThemeDialogWindow = 11,
   kThemePlainDialogWindow = 12,
   kThemeShadowDialogWindow = 13,
   kThemePopupWindow = 14,
   kThemeUtilitySideWindow = 15
};

typedef UInt16 ThemeWindowAttributes;
enum {
   kThemeWindowHasCloseBox = (1 << 0),
   kThemeWindowHasCollapseBox = (1 << 1),
   kThemeWindowHasHorizontalZoom = (1 << 2),
   kThemeWindowHasFullZoom = (1 << 3),
   kThemeWindowHasTitleText = (1 << 4),
   kThemeWindowHasResizeBar = (1 << 5),
   kThemeWindowIsSheet = (1 << 6),
   kThemeWindowIsToolbar = (1 << 7),
   kThemeWindowHasGrowBox = (1 << 8),
   kThemeWindowHasSidebar = (1 << 9)
};

typedef UInt16 ThemeTitleBarWidget;
enum {
   kThemeTitleBarWidgetCloseBox = 0,
   kThemeTitleBarWidgetCollapseBox = 1,
   kThemeTitleBarWidgetZoomBox = 2
};

typedef UInt16 ThemeTabStyle;
enum {
   kThemeTabStylePlain = 0,
   kThemeTabStyleNormal = 1
};

typedef UInt16 ThemeTabDirection;
enum {
   kThemeTabNorth = 0,
   kThemeTabSouth = 1,
   kThemeTabEast = 2,
   kThemeTabWest = 3
};

// A tab's place in the run of tabs.
enum {
   kThemeTabFront = 0,
   kThemeTabNonFront = 1,
   kThemeTabFrontInactive = 2,
   kThemeTabNonFrontInactive = 3,
   kThemeTabFrontUnavailable = 4,
   kThemeTabNonFrontPressed = 5
};

typedef UInt16 ThemeMenuType;
enum {
   kThemeMenuTypePullDown = 0,
   kThemeMenuTypeHierarchical = 1,
   kThemeMenuTypePopUp = 2
};

typedef UInt16 ThemeMenuItemType;
enum {
   kThemeMenuItemPlain = 0,
   kThemeMenuItemNoBackground = 1,
   kThemeMenuItemHierarchical = 2
};

typedef UInt16 ThemeMenuState;
enum {
   kThemeMenuActive = 0,
   kThemeMenuSelected = 1,
   kThemeMenuDisabled = 2
};

typedef UInt16 ThemeMenuBarState;
enum {
   kThemeMenuBarNormal = 0,
   kThemeMenuBarInactive = 1
};

// Which way a theme-drawn arrow points.
typedef UInt16 ThemeArrowOrientation;
enum {
   kThemeArrowLeft = 0,
   kThemeArrowRight = 1,
   kThemeArrowUp = 2,
   kThemeArrowDown = 3
};

// The size of the arrow of a pop-up button.
typedef UInt16 ThemePopupArrowSize;
enum {
   kThemePopupArrowSmall = 0,
   kThemePopupArrowMedium = 1,
   kThemePopupArrowLarge = 2
};

// Which way a grow box grows its window.
typedef UInt16 ThemeGrowDirection;
enum {
   kThemeGrowNone = 0,
   kThemeGrowUp = 1,
   kThemeGrowDown = 2,
   kThemeGrowLeft = 3,
   kThemeGrowRight = 4
};

// The background a theme paints behind its content.
typedef UInt16 ThemeBackgroundKind;
enum {
   kThemeBackgroundMetal = 0,
   kThemeBackgroundTabPane = 1
};

// The system font a theme draws with. HIThemeGetUIFontType() maps these to the CTFontUIFontType of the same name.
typedef UInt16 ThemeFontID;
enum {
   kThemeSystemFont = 0,
   kThemeSmallSystemFont = 1,
   kThemeSmallEmphasizedSystemFont = 2,
   kThemeEmphasizedSystemFont = 3,
   kThemeApplicationFont = 4,
   kThemeViewsFont = 5,
   kThemeMenuItemFont = 6,
   kThemeMenuItemCmdKeyFont = 7,
   kThemeMenuItemMarkFont = 8,
   kThemeMenuTitleFont = 9,
   kThemeWindowTitleFont = 10,
   kThemeUtilityWindowTitleFont = 11,
   kThemePushButtonFont = 12,
   kThemeLabelFont = 13,
   kThemeMiniSystemFont = 14,
   kThemeToolbarFont = 15,
   kThemeAlertHeaderFont = 16,
   kThemeSystemFontDetail = 17,
   kThemeSystemFontDetailEmphasized = 18,
   kThemeSpecifiedFont = 19
};

// The colour a theme draws text in, for part and state.
typedef UInt16 ThemeTextColor;
enum {
   kThemeTextColorDialogInactive = 0,
   kThemeTextColorAlertInactive = 1,
   kThemeTextColorBlack = 2,
   kThemeTextColorWhite = 3,
   kThemeTextColorPlacardInactive = 4,
   kThemeTextColorMenuItemSelected = 5,
   kThemeTextColorMenuItemDisabled = 6,
   kThemeTextColorSystemDetail = 7,
   kThemeTextColorWindowHeaderInactive = 8,
   kThemeTextColorDocumentWindowTitleInactive = 9,
   kThemeTextColorMovableModalWindowTitleInactive = 10,
   kThemeTextColorUtilityWindowTitleInactive = 11,
   kThemeTextColorModelessDialogInactive = 12,
   kThemeTextColorPopupWindowTitleInactive = 13,
   kThemeTextColorPopupButtonInactive = 14,
   kThemeTextColorPopupLabelInactive = 15,
   kThemeTextColorRootMenuSelected = 16,
   kThemeTextColorRootMenuDisabled = 17,
   kThemeTextColorBevelButtonInactive = 18,
   kThemeTextColorBevelButtonStickyInactive = 19,
   kThemeTextColorPushButtonInactive = 20,
   kThemeTextColorPushButtonPressed = 21,
   kThemeTextColorTabFrontInactive = 22,
   kThemeTextColorTabNonFrontInactive = 23
};

// The size of the arrow a theme draws.
typedef UInt16 ThemeArrowSize;
enum {
   kThemeArrow3pt = 0,
   kThemeArrow5pt = 1,
   kThemeArrow9pt = 2
};

// The parts of the scroll bar a theme draws, under their older names.
enum {
   kAppearancePartUpButton = 1,
   kAppearancePartDownButton = 2,
   kAppearancePartPageUpArea = 3,
   kAppearancePartPageDownArea = 4,
   kAppearancePartIndicator = 5
};

// The regions of a window the appearance code reports hit tests for.
enum {
   kAppearanceRegionTitleBar = 1,
   kAppearanceRegionCloseBox = 2,
   kAppearanceRegionCollapseBox = 3,
   kAppearanceRegionZoomBox = 4,
   kAppearanceRegionContent = 5,
   kAppearanceRegionDrag = 6,
   kAppearanceRegionStructure = 7,
   kAppearanceRegionTitleProxyIcon = 8
};

// The cursors the theme provides.
typedef SInt16 ThemeCursor;
enum {
   kThemeArrowCursor = 0,
   kThemePoofCursor = 1
};

// The window widgets a theme draws in a title bar.
enum {
   kThemeWidgetCloseBox = 0,
   kThemeWidgetCollapseBox = 1,
   kThemeWidgetZoomBox = 2,
   kThemeWidgetDirtyCloseBox = 3,
   kThemeWidgetToolbarButton = 4
};

#endif
