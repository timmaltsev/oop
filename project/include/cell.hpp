#ifndef CELL_HPP
#define CELL_HPP

enum class CellType {
    Empty,
    Occupied
};

class Cell {
private:
    CellType m_Type;

public:
    Cell();

    void setType(CellType new_type);
    CellType getType() const;
};

#endif