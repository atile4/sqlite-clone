void cursor_advance(Cursor* cursor) {
    uint32_t page_num = cursor->page_num;
    void* node = get_page(cursor->table->pager, page_num);
    
    cursor->cell_num += 1;
    if (cursor->cell_num >= (*leaf_node_num_cells(node))) {
        // advance to next leaf node
        uint32_t next_page_num = *leaf_node_next_leaf(node);
        if (next_page_num == 0) {
            // this was rightmost leaf
            cursor->end_of_table = true;
        }
        else {
            cursor->page_num = next_page_num;
            cursor->cell_num = 0;
        }
    }
}

void* cursor_value(Cursor* cursor) {
    uint32_t page_num = cursor->page_num;

    void* page = get_page(cursor->table->pager, page_num);

    return leaf_node_value(page, cursor->cell_num);
}



