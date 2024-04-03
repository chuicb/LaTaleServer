#pragma 

enum MsgLog_Priority
{
	LOG_TRACE = 01,			// Messages indicating function-calling sequence 
	LOG_DEBUG = 02,			// Messages that contain information normally of use only when debugging a program
	LOG_WARNING = 04,		
	LOG_ERROR = 010,		// error msg
	LOG_CRITICAL = 020,		// Critical conditions, such as hard device errors 
	LOG_MAX = LOG_CRITICAL
};



