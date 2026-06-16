#ifndef ERROR_HANDLER_HPP
#define ERROR_HANDLER_HPP

#ifdef __cplusplus
extern "C" {
#endif

void Error_Handler(const char* msg);
void HAL_MspInit(void);

#ifdef __cplusplus
}
#endif

#endif // ERROR_HANDLER_HPP