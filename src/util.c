#include "util.h"
#include <strsafe.h>
#include <stdarg.h>

// yes, this code is very slooow,
// but it is only used once in cell state initialization
void util_shuffle(unsigned *arr, const unsigned length, const unsigned times)
{
	for (int i = 0; i < times; i++)
	{
		int j = util_random(0, length - 1);
		int w = util_random(0, length - 1);

		if (j == w)
			continue;

		unsigned temp = arr[j];
		arr[j] = arr[w];
		arr[w] = temp;
	}
}

void util_show_error(LPCWSTR format, ...)
{
	va_list args;
	va_start(args, format);

	DWORD error = GetLastError();

	WCHAR buf[512];
	StringCbVPrintfW(buf, 512, format, args);

	// Add the error code to the text
	WCHAR buf_final[1024];
	StringCbPrintfW(buf_final, 1024, L"%s\n\nError code: 0x%08X", buf, error);

	MessageBoxW(NULL, buf_final, L"Error!", MB_ICONERROR | MB_OK);

	va_end(args);
	exit(1);
}

float util_max(unsigned int size, float *values)
{
	if (size == 0)
		return -1;

	float max = 0;
	for (int i = 0; i < size; i++)
		if (values[i] > max)
			max = values[i];
	return max;
}