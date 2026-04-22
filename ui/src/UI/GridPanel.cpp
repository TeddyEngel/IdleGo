#include "UI/GridPanel.hpp"

GridPanel::GridPanel(int x, int y, int columns, int cellWidth, int cellHeight, int columnSpacing, int rowSpacing)
    : _columns(columns)
    , _cellWidth(cellWidth)
    , _cellHeight(cellHeight)
    , _columnSpacing(columnSpacing)
    , _rowSpacing(rowSpacing)
{
    setPosition(x, y);
}

void GridPanel::setColumns(int columns)
{
    _columns = columns;
    layoutChildren();
}

void GridPanel::setCellSize(int width, int height)
{
    _cellWidth = width;
    _cellHeight = height;
    layoutChildren();
}

void GridPanel::setSpacing(int columnSpacing, int rowSpacing)
{
    _columnSpacing = columnSpacing;
    _rowSpacing = rowSpacing;
    layoutChildren();
}

int GridPanel::getTotalWidth() const
{
    if (_columns <= 0)
        return 0;
    return _columns * _cellWidth + (_columns - 1) * _columnSpacing;
}

int GridPanel::getTotalHeight() const
{
    int rows = getRowCount();
    if (rows <= 0)
        return 0;
    return rows * _cellHeight + (rows - 1) * _rowSpacing;
}

int GridPanel::getRowCount() const
{
    int childCount = static_cast<int>(getChildren().size());
    if (childCount == 0 || _columns <= 0)
        return 0;
    return (childCount + _columns - 1) / _columns;
}

void GridPanel::layoutChildren()
{
    const auto& children = getChildren();
    int index = 0;

    for (const auto& child : children)
    {
        int row = index / _columns;
        int col = index % _columns;

        int cellX = col * (_cellWidth + _columnSpacing);
        int cellY = row * (_cellHeight + _rowSpacing);

        child->setPosition(cellX, cellY);
        ++index;
    }
}

void GridPanel::onInit()
{
    layoutChildren();
}
