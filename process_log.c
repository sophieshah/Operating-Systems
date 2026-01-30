#include <sys/syscall.h>
#include <unistd.h>
#include "process_log.h"
#include <stdlib.h>
#include <stdio.h>
#include <sys/types.h>

int get_proc_log_level(){
        return syscall(GET_LOG_LEVEL);
}

int set_proc_log_level(int new_level){
	return syscall(SET_LOG_LEVEL, new_level);
}

int proc_log_message(int level, char *message){
        return syscall(PROC_LOG_CALL, message, level);
}


int* retrieve_set_level_params(int new_level){
	int* params = (int*)malloc(sizeof(int) * 3);
	params[0] = SET_LOG_LEVEL;
	params[1] = 1;
	params[2] = new_level;
	return params;
}

int* retrieve_get_level_params(){
        int* params = (int*)malloc(sizeof(int) * 2);
        params[0] = GET_LOG_LEVEL;
	params[1] = 0;
        return params;
}

int interpret_set_level_result(int ret_value){
	if(ret_value == -1){
		printf("Failed to set process_log level: System call returned -1\n");
		return -1;
	}
	return ret_value;
}

int interpret_get_level_result(int ret_value){
	if(ret_value == -1){
		printf("Failed to get process_log level: System call returned -1\n");
                return -1;
        }
        return ret_value;
}

int interpret_log_message_result(int ret_value){
	if(ret_value == -1){
		printf("Failed to log message: System call returned -1\n");
                return -1;
        }
        return ret_value;
}
