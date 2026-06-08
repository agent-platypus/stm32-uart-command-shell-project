/*
 * user_uart.c
 *
 *  Created on: Jun 2, 2026
 *      Author: danie
 */
#include "string.h"
#include "main.h"
#include "user_uart.h"
#include "stdio.h"


static const uint8_t debug_messages[8][DBG_MSG_LEN] = {

		"UART connected",
		"-> Parity Bit Configuration Error\n",
		" -> UART Rx Busy\n",
		" -> Expected number of bytes not received\n",
		"Transmitting received UART message = ",
		"UART Reception Error with status ",
		"Verifying tokens ",
		"Verifiying associated command code "

};

struct command_pair {
	  char* input;
	  uint8_t cmd_code;
};

struct command_length_pair {
	  char* cmd;
	  uint8_t cmd_length;
};
static const struct command_pair command_LUT[NUM_CMD] = {
		{"toggle", CMD_TOGGLE},
		{"set", CMD_SET},
		{"status", CMD_STATUS},
		{"help", CMD_HELP},
		{"get", CMD_GET},
		{"reset", CMD_RESET}
};

static const struct command_length_pair command_verbs[NUM_CMD] = {
		{"toggle", 6},
		{"set", 3},
		{"status", 6},
		{"help", 4},
		{"get", 3},
		{"reset", 5}
};

static char delimiter[] = " ";
extern UART_HandleTypeDef huart2;


void printf_hal_status(HAL_StatusTypeDef HAL_status) {

	HAL_UART_Transmit(&huart2, debug_messages[RX_ERROR], DBG_MSG_LEN, 1000);
	uint8_t status = HAL_status + '0'; // ascii conversion
	HAL_UART_Transmit(&huart2, &status, 1, 1000);
	HAL_UART_Transmit(&huart2, debug_messages[HAL_status], DBG_MSG_LEN, 1000);

}

void parse_cmd() {

	  uint8_t command_buffer[COMMAND_MAX_SIZE] = {};
	  uint8_t curr_idx = 0;
	  uint8_t incoming_char = 0;
	  HAL_StatusTypeDef uart_rx_status;

	  do {
		  uart_rx_status = HAL_UART_Receive(&huart2, &incoming_char, 1, 100000);
		  if (uart_rx_status == HAL_OK) {
			  command_buffer[curr_idx] = incoming_char;
			  curr_idx++;
		  }
		  else {
			 printf_hal_status(uart_rx_status);
		  }
	  } while(curr_idx < COMMAND_MAX_SIZE && incoming_char != '\r' && incoming_char != '\n');

	  HAL_UART_Transmit(&huart2, debug_messages[TX_CMD], DBG_MSG_LEN, 1000);
	  HAL_UART_Transmit(&huart2, command_buffer, COMMAND_MAX_SIZE, 1000);

	  char* token = strtok((char*)command_buffer, delimiter);

	  char command_tokens[3][TOKEN_MAX_SZ] = {};

	  for(int i = 0; i < strlen(token); i++) {
		  command_tokens[0][i] = token[i];
	  }

//	  HAL_UART_Transmit(&huart2, debug_messages[TOKEN_TX], DBG_MSG_LEN, 1000);

	  for(int i = 1; i < 3; i++) {
		  token = strtok(NULL, delimiter);
		  for(int j = 0; j < strlen(token); j++) {
			  command_tokens[i][j] = token[j];
		  }
	  }

	  int command_code = process_token(command_tokens[0], strlen(command_tokens[0]));
//	  uint8_t nextline[2] = "\n";
//
//	  for(int i = 0; i < 3; i++) {
//		  HAL_UART_Transmit(&huart2, (uint8_t*)command_tokens[i], sizeof(command_tokens[i]), 1000);
//		  HAL_UART_Transmit(&huart2, nextline, 2, 1000);
//	  }

	  uint8_t test_code = command_code + '0';


	  HAL_UART_Transmit(&huart2, debug_messages[CMD_CODE_VERIFICATION], DBG_MSG_LEN, 1000);
	  HAL_UART_Transmit(&huart2, &test_code, 1, 1000);

}

void UART_connection_verified() {
	  HAL_UART_Transmit(&huart2, debug_messages[CONNECTED], DBG_MSG_LEN, 1000);
}

int process_token(const char* cmd_token, uint8_t token_len) {
	for(int i = 0; i < NUM_CMD; i++) {
		int isMatching = check_cmd(cmd_token, command_verbs[i].cmd, token_len, command_verbs[i].cmd_length);
		if(isMatching == 1) {
			return i;
		}
	}

	return -1;

}

void toggle_handler() {

}

void adjust_handler() {

}

void status_handler() {

}

int check_cmd(const char* token, const char* cmd_verb, uint8_t token_len, uint8_t cmd_verb_len) {

	if (token == NULL || cmd_verb == NULL || token_len != cmd_verb_len || token_len < 1) {
		return 0;
	}

	for(int idx = 0; idx < token_len; idx++) {
		if(token[idx] != cmd_verb[idx]) {
			return 0;
		}
	}

	return 1;
}




