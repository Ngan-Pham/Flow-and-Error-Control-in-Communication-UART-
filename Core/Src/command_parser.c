#include "command_parser.h"
#include <string.h>

typedef enum {
  PARSER_WAIT_START,
  PARSER_READ_CMD
} ParserState;

uint8_t command_flag = 0;
uint8_t command_data = CMD_NONE;

static ParserState parser_state = PARSER_WAIT_START;
static uint8_t read_index = 0;
static char cmd_buf[MAX_BUFFER_SIZE];
static uint8_t cmd_idx = 0;

void command_parser_fsm(void)
{
  while (read_index != index_buffer)
  {
    uint8_t ch = buffer[read_index++];
    if (read_index >= MAX_BUFFER_SIZE)
    {
      read_index = 0;
    }

    switch (parser_state)
    {
      case PARSER_WAIT_START:
        if (ch == '!')
        {
          cmd_idx = 0;
          parser_state = PARSER_READ_CMD;
        }
        break;

      case PARSER_READ_CMD:
        if (ch == '!')
        {
          cmd_idx = 0;
        }
        else if (ch == '#')
        {
          cmd_buf[cmd_idx] = '\0';
          if (strcmp(cmd_buf, "RST") == 0)
          {
            command_data = CMD_RST;
            command_flag = 1;
          }
          else if (strcmp(cmd_buf, "OK") == 0)
          {
            command_data = CMD_OK;
            command_flag = 1;
          }
          parser_state = PARSER_WAIT_START;
        }
        else
        {
          if (cmd_idx < (MAX_BUFFER_SIZE - 1))
          {
            cmd_buf[cmd_idx++] = (char)ch;
          }
          else
          {
            parser_state = PARSER_WAIT_START;
          }
        }
        break;
    }
  }
}
