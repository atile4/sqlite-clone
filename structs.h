typedef struct {
    int file_descriptor;
    uint32_t file_length;
    void* pages [TABLE_MAX_PAGES];
} Pager;


typedef struct {
    Pager* pager;
    uint32_t num_rows;
    void* pages[TABLE_MAX_PAGES];
} Table;

typedef struct {
    Table* table;
    uint32_t row_num;
    bool end_of_table; // Indicates a position one past the last element
} Cursor;

typedef struct {
    uint32_t id;
    char username[COLUMN_USERNAME_SIZE + 1];
    char email[COLUMN_EMAIL_SIZE + 1];
} Row;

