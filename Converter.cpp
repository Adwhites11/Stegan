#include "Converter.h"

System::String^ Convert_wchar_to_String(wchar_t* ch)
{
	System::String^ str;
	for (int i = 0; ch[i] != '\0'; i++)
		str += wchar_t(ch[i]);
	return str;
}

wchar_t* Convert_String_to_wchar(System::String^ string)
{
	using namespace System::Runtime::InteropServices;
	return (wchar_t*)(void*)Marshal::StringToHGlobalUni(string);
}