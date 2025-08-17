#include<Windows.h>
#include<stdio.h>
#include "structs.h"


#ifndef STRUCTS // if u dont defin the structs u will use the default PEB struct provided from microsoft which contains reserved members
#include <winternl.h>
#endif // !STRUCTS



BOOL IsStringEqual(IN LPCWSTR lpStr1, IN LPCWSTR lpStr2) {


	WCHAR Str1[MAX_PATH];
	WCHAR Str2[MAX_PATH];

	int length1 = lstrlenW(lpStr1);
	int length2 = lstrlenW(lpStr2);

	int i = 0;
	int j = 0;

	if (length1 >= MAX_PATH || length2 >= MAX_PATH) {
		return FALSE;
	}

	// converting the provided strings (Module Names) to lowercase string

	for (i = 0; i < length1; i++) {
		Str1[i] = (WCHAR)tolower(lpStr1[i]);
	}
	
	Str1[i++] = L'\0';


	for (j = 0; j < length2; j++) {
		Str2[j] = (WCHAR)tolower(lpStr2[j]);
	}

	Str2[j++] = L'\0';


	// comparing the two strings after converting them to lowercase strings
	if (lstrcmpiW(Str1, Str2) == 0) {
		return TRUE;
	}

	return FALSE;
}


HMODULE CustomGetModuleHandle(IN LPCWSTR lpModuleName) {


	// getting the PEB structure from the TEB structure which located in the GS register

#ifdef _WIN64 // if we compile the program with 64-bit
	PPEB pPEB = (PEB*)(__readgsqword(0x60));
#elif _WIN32 // if we compile the program with 32-bit
	PPEB pPEB = (PEB*)(__readgsdword(0x30));
#endif

	// getting the ldr which contain the contain the doubly-linked list member
	PPEB_LDR_DATA pLdr = (PPEB_LDR_DATA)(pPEB->Ldr);

	// getting the first element in the linked-list that containing info's about the first module
	PLDR_DATA_TABLE_ENTRY pLdrDataTabe = (PLDR_DATA_TABLE_ENTRY)(pLdr->InMemoryOrderModuleList.Flink);

	while (pLdrDataTabe) {

		// checking if we have a dll 
		if (pLdrDataTabe->FullDllName.Length != NULL) {

			if (IsStringEqual(pLdrDataTabe->FullDllName.Buffer, lpModuleName)) {
				wprintf(L"[+] Found Dll \"%s\" \n", pLdrDataTabe->FullDllName.Buffer);
#ifdef STRUCTS
				return (HMODULE)(pLdrDataTabe->InInitializationOrderLinks.Flink);
#else 
				return (HMODULE)(pLdrDataTabe->Reserved2[0]);
#endif
			}
			
		}
		else {
			break;
		}

		// go to the next elemment in the linked-list
		pLdrDataTabe = *(PLDR_DATA_TABLE_ENTRY*)(pLdrDataTabe);
	}

	return NULL;
}


int main() {

	printf("[i] Original 0x%p \n", GetModuleHandleW(L"NTDLL.DLL"));

	printf("[i] Replacement 0x%p \n", CustomGetModuleHandle(L"NTDLL.DLL"));

	printf("[#] Press <Enter> To Quit ... ");
	getchar();

	return 0;


}