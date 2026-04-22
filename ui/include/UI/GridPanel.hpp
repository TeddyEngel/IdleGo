#ifndef GRID_PANEL_HPP
#define GRID_PANEL_HPP

#include "Element.hpp"

#include <functional>
#include <vector>

class GridPanel : public Element
{
public:
    GridPanel(int x, int y, int columns, int cellWidth, int cellHeight, int columnSpacing = 0, int rowSpacing = 0);

    void setColumns(int columns);
    void setCellSize(int width, int height);
    void setSpacing(int columnSpacing, int rowSpacing);

    int getColumns() const { return _columns; }
    int getCellWidth() const { return _cellWidth; }
    int getCellHeight() const { return _cellHeight; }
    int getColumnSpacing() const { return _columnSpacing; }
    int getRowSpacing() const { return _rowSpacing; }

    int getTotalWidth() const;
    int getTotalHeight() const;
    int getRowCount() const;

    void layoutChildren();

protected:
    void onInit() override;

private:
    int _columns;
    int _cellWidth;
    int _cellHeight;
    int _columnSpacing;
    int _rowSpacing;
};

#endif
