#ifndef DATEPICKERSTYLE_H
#define DATEPICKERSTYLE_H


#include <MWidgetStyle>
#include <MScalableImage>
#include <QColor>
#include <QFont>
#include <QString>

class Q_DECL_EXPORT DatePickerStyle : public MWidgetStyle
{
    Q_OBJECT
    M_STYLE(DatePickerStyle)

    M_STYLE_ATTRIBUTE(int, cellWidth, CellWidth)
    M_STYLE_ATTRIBUTE(int, cellHeight, CellHeight)
    M_STYLE_ATTRIBUTE(int, dayNameCellHeight, DayNameCellHeight)
    M_STYLE_ATTRIBUTE(int, weekNumberCellWidth, WeekNumberCellWidth)
    M_STYLE_ATTRIBUTE(int, leftOffset, LeftOffset)
    M_STYLE_ATTRIBUTE(QFont, currentDayFont, CurrentDayFont)
    M_STYLE_ATTRIBUTE(QFont, selectedCurrentDayFont, SelectedCurrentDayFont)
    M_STYLE_ATTRIBUTE(QFont, selectedDayFont, SelectedDayFont)
    M_STYLE_ATTRIBUTE(QFont, currentMonthFont, CurrentMonthFont)
    M_STYLE_ATTRIBUTE(QFont, otherMonthFont, OtherMonthFont)
    M_STYLE_ATTRIBUTE(QFont, currentMonthSundayFont, CurrentMonthSundayFont)
    M_STYLE_ATTRIBUTE(QFont, otherMonthSundayFont, OtherMonthSundayFont)
    M_STYLE_ATTRIBUTE(QFont, weekDayNameFont, WeekDayNameFont)
    M_STYLE_ATTRIBUTE(QFont, weekNumberFont, WeekNumberFont)
    M_STYLE_ATTRIBUTE(QColor, currentDayColor, CurrentDayColor)
    M_STYLE_ATTRIBUTE(QColor, selectedCurrentDayColor, SelectedCurrentDayColor)
    M_STYLE_ATTRIBUTE(QColor, selectedDayColor, SelectedDayColor)
    M_STYLE_ATTRIBUTE(QColor, currentMonthColor, CurrentMonthColor)
    M_STYLE_ATTRIBUTE(QColor, otherMonthColor, OtherMonthColor)
    M_STYLE_ATTRIBUTE(QColor, currentMonthSundayColor, CurrentMonthSundayColor)
    M_STYLE_ATTRIBUTE(QColor, otherMonthSundayColor, OtherMonthSundayColor)
    M_STYLE_ATTRIBUTE(QColor, weekDayNameColor, WeekDayNameColor)
    M_STYLE_ATTRIBUTE(QColor, weekDayNameWeekendColor, WeekDayNameWeekendColor)
    M_STYLE_ATTRIBUTE(QColor, weekNumberColor, WeekNumberColor)
    M_STYLE_PTR_ATTRIBUTE(MScalableImage*, currentDayImage, CurrentDayImage)
    M_STYLE_PTR_ATTRIBUTE(MScalableImage*, selectedCurrentDayImage, SelectedCurrentDayImage)
    M_STYLE_PTR_ATTRIBUTE(MScalableImage*, selectedDayImage, SelectedDayImage)
    M_STYLE_PTR_ATTRIBUTE(MScalableImage*, currentMonthImage, CurrentMonthImage)
    M_STYLE_PTR_ATTRIBUTE(MScalableImage*, otherMonthImage, OtherMonthImageImage)
    M_STYLE_PTR_ATTRIBUTE(MScalableImage*, currentDayHighlightImage, CurrentDayHighlightImage)
    M_STYLE_PTR_ATTRIBUTE(MScalableImage*, weekendDayHighlightImage, weekendDayHighlightImage)
    M_STYLE_PTR_ATTRIBUTE(MScalableImage*, selectedDayHighlightImage, SelectedDayHighlightImage)
    M_STYLE_PTR_ATTRIBUTE(MScalableImage*, currentMonthHighlightImage, CurrentMonthHighlightImage)
    M_STYLE_PTR_ATTRIBUTE(MScalableImage*, otherMonthHighlightImage, OtherMonthHighlightImageHighlightImage)
    M_STYLE_ATTRIBUTE(int, highlightImageYOffset, HighlightImageYOffset)
    M_STYLE_ATTRIBUTE(QString, nextButtonStyle, NextButtonStyle)
    M_STYLE_ATTRIBUTE(QString, prevButtonStyle, PrevButtonStyle)
    M_STYLE_ATTRIBUTE(QString, monthButtonStyle, MonthButtonStyle)
    M_STYLE_ATTRIBUTE(QString, magnifierStyle, MagnifierStyle)
    M_STYLE_ATTRIBUTE(QString, monthDialogSheetStyle, MonthDialogSheetStyle)
    M_STYLE_ATTRIBUTE(QString, monthDialogSheetHeaderStyle, MonthDialogSheetHeaderStyle)
    M_STYLE_ATTRIBUTE(QString, monthDialogListStyle, MonthDialogListStyle)
    M_STYLE_ATTRIBUTE(QString, monthDialogListItemStyle, MonthDialogListItemStyle)
    M_STYLE_ATTRIBUTE(QString, monthDialogListItemTitleStyle, MonthDialogListItemTitleStyle)
};

class Q_DECL_EXPORT DatePickerStyleContainer : public MWidgetStyleContainer
{
    M_STYLE_CONTAINER(DatePickerStyle)
};

#endif
