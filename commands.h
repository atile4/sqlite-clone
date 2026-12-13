// processing commands
typedef enum {
    META_COMMAND_SUCCESS,
    META_UNRECOGNIZED_COMMAND
} MetaCommandResult;

typedef enum {
    PREPARE_SUCCESS, 
    PREAPRE_NEGATIVE_ID,
    PREPARE_UNRECOGNIZED_STATEMENT, 
    PREPARE_SYNTAX_ERROR, 
    PREPARE_STRING_TOO_LONG } PrepareResult;

MetaCommandResult do_meta_command(InputBuffer* input_buffer, Table* table) {
    if (strcmp(input_buffer->buffer, ".exit") == 0) {
        db_close(table);
        close_input_buffer(input_buffer);
        exit(EXIT_SUCCESS);
    }
    else {
        return META_UNRECOGNIZED_COMMAND;
    }
}