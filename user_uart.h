/*
 * user_uart.h
 *
 *  Created on: Jun 2, 2026
 *      Author: danie
 */

#ifndef APPLICATION_USER_CORE_USER_UART_H_
#define APPLICATION_USER_CORE_USER_UART_H_


#define COMMAND_MAX_SIZE 100
#define DBG_MSG_LEN 50
#define TOKEN_MAX_SZ 15
#define NUM_CMD 6

typedef enum {

	CONNECTED,
	RX_ERROR_PARITY,
	RX_ERROR_BUSY,
	RX_ERROR_NUMBITS_MISMATCH,
	TX_CMD,
	RX_ERROR,
	TOKEN_TX,
	CMD_CODE_VERIFICATION

} Debug_Msg_Label;

typedef enum {

	CMD_TOGGLE,
	CMD_SET,
	CMD_STATUS,
	CMD_HELP,
	CMD_GET,
	CMD_RESET

} Command_Code;

typedef enum {
	TOKEN_INVALID,
	TOKEN_VALID
} Token_Status;

void UART_connection_verified();
void printf_hal_status(HAL_StatusTypeDef HAL_status);
void parse_cmd();
int process_token(const char* cmd_token, uint8_t token_len);
void toggle_handler();
void adjust_handler();
void status_handler();
int check_cmd(const char* token, const char* cmd_verb, uint8_t token_len, uint8_t cmd_verb_len);

#endif /* APPLICATION_USER_CORE_USER_UART_H_ */
