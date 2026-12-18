# SQLite Clone

Simple database clone of SQLite, built in C and tested with RSpec.

## How it works

### Frontend

Accept commands or statements from user through terminal

- `.exit`
- `select`, `insert`

### Backend (meat and potatoes)

Rows are stored in a B-tree, which is made up of nodes. Each node occupies one **page**: a fixed-size 4,096-byte block. Pages are laid out consecutively in the database file, so page 0 starts at byte 0, page 1 at byte 4,096, etc. The root node starts on page 0.

The **pager** manages moving pages between the database file and memory. It caches pages by page number: when the tree requests a page, the pager returns its cached copy or reads it from disk. When the database closes, cached pages are written back to the file.

There are two kinds of tree nodes:

- **Internal nodes** hold separator keys and child page numbers. They guide a search to the leaf page that may contain a requested key; they do not hold rows.
- **Leaf nodes** hold rows sorted by ID. Each cell stores the row's ID as its key, followed by the serialized row data. A serialized row is 293 bytes: a 4-byte ID, a 33-byte username field, and a 256-byte email field. Including the 4-byte key, each cell is 297 bytes. With a 14-byte leaf header, a page can hold up to 13 cells. Leaf nodes also link to the next leaf, so a full table scan can move through rows in order.

When a leaf is full, an insert splits it into two leaf pages and updates the tree's internal nodes. This lets the tree grow while keeping searches efficient.

A **cursor** represents a position in the tree. It stores a page number and a cell number, rather than a copy of the row. The program uses it to find a row or insertion position, read the row from the cached page, and advance through cells and then into the next leaf during `select`.
