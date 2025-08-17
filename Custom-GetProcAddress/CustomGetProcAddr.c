#include<stdio.h>
#include<windows.h>


// custom CreateProcAddr WinAPI that retrieve the address of a function from a DLL
FARPROC CustomCreateProcAddress(IN HANDLE hModule, IN LPCSTR lpFuncName) {


	PBYTE pBase = (PBYTE)(hModule);

	// getting the Dos-header of dll file
	PIMAGE_DOS_HEADER pImgDosHdr = (PIMAGE_DOS_HEADER)pBase;
	if (pImgDosHdr->e_magic != IMAGE_DOS_SIGNATURE) {
		return NULL;
	}

	// getting the NT-Headers
	PIMAGE_NT_HEADERS pImgNtHdrs = (PIMAGE_NT_HEADERS)(pBase + pImgDosHdr->e_lfanew);
	if (pImgNtHdrs->Signature != IMAGE_NT_SIGNATURE) {
		return NULL;
	}

	// getting the Optional-Header
	IMAGE_OPTIONAL_HEADER ImgOptHdr = pImgNtHdrs->OptionalHeader;

	//getting the Exports table from the data-directory which is located in the Optional-Headers
	PIMAGE_EXPORT_DIRECTORY pImgExportDir = (PIMAGE_EXPORT_DIRECTORY)(pBase + ImgOptHdr.DataDirectory[IMAGE_DIRECTORY_ENTRY_EXPORT].VirtualAddress);

	//getting the Function's names address array from the export table
	PDWORD pFunctionNameArray = (PDWORD)(pBase + pImgExportDir->AddressOfNames);

	// getting the function's addresses array form the export table 
	PDWORD pFunctionAddrArray = (PDWORD)(pBase + pImgExportDir->AddressOfFunctions);

	// getting the function's ordinals addresses array form the export table
	PWORD pFunctionOrdinalArray = (PWORD)(pBase + pImgExportDir->AddressOfNameOrdinals);

	// looping throw all the existing funcitons in the dll file
	for (DWORD i = 0; i < pImgExportDir->NumberOfFunctions; i++) {

		//getting the name of the i (th) function
		CHAR* functionName = (CHAR*)(pBase + pFunctionNameArray[i]);

		//getting the address of the i (th) function
		PVOID pFunctionAddr = (PVOID)(pBase + pFunctionAddrArray[pFunctionOrdinalArray[i]]);

		
		if (strcmp(lpFuncName, functionName) == 0 ){s
			return pFunctionAddr;
		}
	}

	return NULL;

}


int main() {


	printf("[+] Original GetProcAddress : 0x%p \n", GetProcAddress(GetModuleHandleA("NTDLL.DLL"), "NtAllocateVirtualMemory"));
	printf("[+] GetProcAddress Replacement : 0x%p \n", CustomCreateProcAddress(GetModuleHandleA("NTDLL.DLL"), "NtAllocateVirtualMemory"));

}