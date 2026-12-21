#include "../csvparser.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static int allocateparsedarray(char **fields) {
  for (int i = 0; i < CSV_PARSER_MAX_FIELDS; i++) {
    fields[i] = malloc(CSV_PARSER_MAX_FIELD_LEN * sizeof(char));
    if (fields[i] == NULL) {
      for (int j = 0; j < i; j++) {
        free(fields[j]);
      }
      return 0;
    }
    memset(fields[i], '\0', CSV_PARSER_MAX_FIELD_LEN * sizeof(char));
  }
  return 1;
}

char *readline(FILE *file, char *line) {
  if (file == NULL) {
    return NULL;
  }
  line = line == NULL ? (char *)malloc(sizeof(char)*CSV_PARSER_MAX_LINE_LENGTH) : line;
  if (line == NULL) {
    return NULL;
  }
  if (fgets(line, CSV_PARSER_MAX_LINE_LENGTH, file) == NULL) {
    free(line);
    return NULL;
  }
  return line;
}

char **parseline(char *line, char* col_separator, char **buffer) {
  int allocated_buffer = 0;
  if (line == NULL) {
    return NULL;
  }
  if (buffer == NULL) {
    buffer = malloc(CSV_PARSER_MAX_FIELDS * sizeof(char *));
    if (buffer == NULL) {
      return NULL;
    }
    allocated_buffer = 1;
    if (!allocateparsedarray(buffer)) {
      free(buffer);
      return NULL;
    }
  }
  char *col_sep = (col_separator == NULL) ? "," : col_separator;
  int flag = 0, current_index = 0, field_index = 0;
  char *current_item = buffer[0];

  for (int i = 0; line[i] != '\0' && line[i] != '\n'; i++) {
    if (line[i] == '\"' && !flag) {
      flag |= CSV_PARSER_QUOTE_FLAG;
    } else if (line[i] == '\"' && flag) {
      flag &= ~CSV_PARSER_QUOTE_FLAG;
    }
    if (line[i] == *col_sep && !flag) {
      field_index++;
      if (field_index >= CSV_PARSER_MAX_FIELDS) {
        if (allocated_buffer) {
          freeparsedline(buffer);
        }
        return NULL;
      }
      current_index = 0;
      current_item = buffer[field_index];
    } else {
      if (current_index >= CSV_PARSER_MAX_FIELD_LEN - 1) {
        if (allocated_buffer) {
          freeparsedline(buffer);
        }
        return NULL;
      }
      current_item[current_index] = line[i];
      current_item[current_index + 1] = '\0';
      current_index++;
    }
  }
  return buffer;
}

void freeparsedline(char **line) {
  if (line == NULL) {
    return;
  }
  for (int i = 0; i < CSV_PARSER_MAX_FIELDS; i++) {
    free(line[i]);
  }
  free(line);
}
