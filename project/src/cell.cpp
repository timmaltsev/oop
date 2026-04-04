#include "../include/cell.hpp"

Cell::Cell() : m_Type(CellType::Empty) {}

void Cell::setType(CellType new_type) {
    m_Type = new_type;
}

CellType Cell::getType() const {
    return m_Type;
}