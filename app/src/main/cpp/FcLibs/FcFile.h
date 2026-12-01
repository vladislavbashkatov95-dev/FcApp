#ifndef __FCFILE_H__
#define __FCFILE_H__

#define _CRT_SECURE_NO_WARNINGS

#define FCFILEDEF static inline

enum FcFie_Error_e{
	FCFILE_ERROR_NOERROR,
#ifdef _FCLIBS_ERROR_FILE
	FCLIBS_ERROR_FILE = _FCLIBS_ERROR_FILE,
#endif

	FCFILE_ERROR_POSIX_EACCES,
	FCFILE_ERROR_POSIX_EDQUOT,
	FCFILE_ERROR_POSIX_EFAULT,
	FCFILE_ERROR_POSIX_EINVAL,
	FCFILE_ERROR_POSIX_ELOOP,
	FCFILE_ERROR_POSIX_EMLINK,
	FCFILE_ERROR_POSIX_ENAMETOOLONG,
	FCFILE_ERROR_POSIX_ENOENT,
	FCFILE_ERROR_POSIX_ENOMEM,
	FCFILE_ERROR_POSIX_ENOSPC,
	FCFILE_ERROR_POSIX_ENOTDIR,
	FCFILE_ERROR_POSIX_EPERM,
	FCFILE_ERROR_POSIX_EROFS,
	FCFILE_ERROR_POSIX_EBADF,
	FCFILE_ERROR_POSIX_BlockDevice,
	FCFILE_ERROR_POSIX_CharacterDevice,
	FCFILE_ERROR_POSIX_Directory,
	FCFILE_ERROR_POSIX_FIFO_PIPE,
	FCFILE_ERROR_POSIX_Symlink,
	FCFILE_ERROR_POSIX_RegularFile,
	FCFILE_ERROR_POSIX_Socket,
	FCFILE_ERROR_POSIX_Unknown,

	FCFILE_ERROR_FUNCTIONPARAMETER,
	FCFILE_ERROR_THEFILEWASNOTOPENED,
	FCFILE_ERROR_FSEEKERROR,
	FCFILE_ERROR_FTELLERROR,
	FCFILE_ERROR_OOM,
	FCFILE_ERROR_FREADERROR,
	FCFILE_ERROR_FCLOSE,
	FCFILE_ERROR_FWRITE,

	FCFILE_ERROR_WINAPI_EXISTS,
	FCFILE_ERROR_WINAPI_PATH_NOT_FOUND,
	FCFILE_ERROR_WINAPI_UNKNOWN
};


#include "FcFile/FcFile_Filesystem.h"


#include <stddef.h>
#include <stdint.h>

#if defined(_WIN32) || defined(_WIN64)
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <windows.h>
#endif

typedef struct _FcFile_t {
    size_t mSize;    
    union {
        void* ptr;
        uint8_t* ptr8;
        uint32_t* ptr32;
    } memory;             
#if defined(_WIN32) || defined(_WIN64)
    HANDLE hFile;
    HANDLE hMapping;
#else
    int    fd;
#endif
} FcFile_t;

typedef struct _FcFile_Reader_t {
	const uint8_t* mStart;    /* Начальный адрес буфера файла */
	const uint8_t* mCurrent;  /* Текущий указатель сканирования */
	const uint8_t* mEnd;      /* Маркер физического конца файла (mStart + mSize) */
} FcFile_Reader_t;

#ifdef __cplusplus
extern "C" {
#endif
    FCFILEDEF FcError_t FcFile(FcFile_t* pFile, const _TCHAR* pFileName);
    FCFILEDEF void      FcFile_Free(FcFile_t* pFile);
	FCFILEDEF const char* FcFile_GetErrorString(FcError_t errorCode);

	FCFILEDEF void     FcFile_Reader_Init(FcFile_Reader_t* pReader, const FcFile_t* pFile);
	FCFILEDEF float    FcFile_Reader_getFloat(FcFile_Reader_t* pReader);
	FCFILEDEF bool     FcFile_Reader_StringNULL(const FcFile_Reader_t* pReader);
	FCFILEDEF bool     FcFile_Reader_compEqualString(const FcFile_Reader_t* pReader, const char* pTargetStr);
	FCFILEDEF int32_t  FcFile_Reader_getInteger(FcFile_Reader_t* pReader);
	FCFILEDEF size_t   FcFile_Reader_getOffset(const FcFile_Reader_t* pReader);
	FCFILEDEF void	   FcFile_Reader_inc(FcFile_Reader_t* pReader);
#ifdef __cplusplus
}
#endif




#include <string.h>
#include <stdlib.h>

#if defined(_WIN32) || defined(_WIN64)
FCFILEDEF FcError_t FcFile_MapWinError(DWORD winErrorCode) {
	switch (winErrorCode) {
	case ERROR_FILE_NOT_FOUND:
		return FCFILE_ERROR_POSIX_ENOENT;
	case ERROR_PATH_NOT_FOUND:
		return FCFILE_ERROR_WINAPI_PATH_NOT_FOUND;
	case ERROR_ACCESS_DENIED:
	case ERROR_SHARING_VIOLATION:
		return FCFILE_ERROR_POSIX_EACCES;
	case ERROR_ALREADY_EXISTS:
	case ERROR_FILE_EXISTS:
		return FCFILE_ERROR_WINAPI_EXISTS;
	case ERROR_NOT_ENOUGH_MEMORY:
	case ERROR_OUTOFMEMORY:
		return FCFILE_ERROR_POSIX_ENOMEM;
	case ERROR_INVALID_PARAMETER:
		return FCFILE_ERROR_POSIX_EINVAL;
	case ERROR_FILENAME_EXCED_RANGE:
		return FCFILE_ERROR_POSIX_ENAMETOOLONG;
	case ERROR_HANDLE_EOF:
		return FCFILE_ERROR_FREADERROR;
	case ERROR_WRITE_FAULT:
		return FCFILE_ERROR_FWRITE;
	case ERROR_INVALID_HANDLE:
		return FCFILE_ERROR_POSIX_EBADF;
	case ERROR_TOO_MANY_LINKS:
		return FCFILE_ERROR_POSIX_EMLINK;
	case ERROR_DISK_FULL:
		return FCFILE_ERROR_POSIX_ENOSPC;
	default:
		return FCFILE_ERROR_WINAPI_UNKNOWN;
	}
}

FCFILEDEF FcError_t FcFile(FcFile_t* pFile, const _TCHAR* pFileName) {
	if (!pFile || !pFileName) {
		return FCFILE_ERROR_FUNCTIONPARAMETER;
	}

	memset(pFile, 0, sizeof(FcFile_t));
	pFile->hFile = INVALID_HANDLE_VALUE;

	pFile->hFile = CreateFile(
		pFileName,
		GENERIC_READ,
		FILE_SHARE_READ,
		NULL,
		OPEN_EXISTING,
		FILE_ATTRIBUTE_NORMAL,
		NULL
	);

	if (pFile->hFile == INVALID_HANDLE_VALUE) {
		return FcFile_MapWinError(GetLastError());
	}

	LARGE_INTEGER fileSize;
	if (!GetFileSizeEx(pFile->hFile, &fileSize)) {
		DWORD err = GetLastError();
		CloseHandle(pFile->hFile);
		pFile->hFile = INVALID_HANDLE_VALUE;
		return FcFile_MapWinError(err);
	}

	if (fileSize.QuadPart == 0) {
		CloseHandle(pFile->hFile);
		pFile->hFile = INVALID_HANDLE_VALUE;
		return FCFILE_ERROR_THEFILEWASNOTOPENED;
	}

	pFile->mSize = (size_t)fileSize.QuadPart;

	pFile->hMapping = CreateFileMapping(
		pFile->hFile,
		NULL,
		PAGE_READONLY,
		0, 0, NULL
	);

	if (!pFile->hMapping) {
		DWORD err = GetLastError();
		CloseHandle(pFile->hFile);
		pFile->hFile = INVALID_HANDLE_VALUE;
		return FcFile_MapWinError(err);
	}

	pFile->memory.ptr = MapViewOfFile(
		pFile->hMapping,
		FILE_MAP_READ,
		0, 0, 0
	);

	if (!pFile->memory.ptr) {
		DWORD err = GetLastError();
		CloseHandle(pFile->hMapping);
		CloseHandle(pFile->hFile);
		pFile->hMapping = NULL;
		pFile->hFile = INVALID_HANDLE_VALUE;
		return FcFile_MapWinError(err);
	}

	return FCFILE_ERROR_NOERROR;
}

FCFILEDEF void FcFile_Free(FcFile_t* pFile) {
	if (!pFile) return;

	if (pFile->memory.ptr) {
		UnmapViewOfFile(pFile->memory.ptr);
		pFile->memory.ptr = NULL;
	}
	if (pFile->hMapping) {
		CloseHandle(pFile->hMapping);
		pFile->hMapping = NULL;
	}
	if (pFile->hFile != INVALID_HANDLE_VALUE) {
		if (!CloseHandle(pFile->hFile)) {
		}
		pFile->hFile = INVALID_HANDLE_VALUE;
	}
	pFile->mSize = 0;
}

#else
#include <fcntl.h>
#include <unistd.h>
#include <errno.h>
#include <sys/stat.h>
#include <sys/mman.h>

FCFILEDEF FcError_t FcFile_MapPosixError(int posixErrorCode) {
	switch (posixErrorCode) {
	case EACCES:       return FCFILE_ERROR_POSIX_EACCES;
	case EDQUOT:       return FCFILE_ERROR_POSIX_EDQUOT;
	case EFAULT:       return FCFILE_ERROR_POSIX_EFAULT;
	case EINVAL:       return FCFILE_ERROR_POSIX_EINVAL;
	case ELOOP:        return FCFILE_ERROR_POSIX_ELOOP;
	case EMLINK:       return FCFILE_ERROR_POSIX_EMLINK;
	case ENAMETOOLONG: return FCFILE_ERROR_POSIX_ENAMETOOLONG;
	case ENOENT:       return FCFILE_ERROR_POSIX_ENOENT;
	case ENOMEM:       return FCFILE_ERROR_POSIX_ENOMEM;
	case ENOSPC:       return FCFILE_ERROR_POSIX_ENOSPC;
	case ENOTDIR:      return FCFILE_ERROR_POSIX_ENOTDIR;
	case EPERM:        return FCFILE_ERROR_POSIX_EPERM;
	case EROFS:        return FCFILE_ERROR_POSIX_EROFS;
	case EBADF:        return FCFILE_ERROR_POSIX_EBADF;
	default:           return FCFILE_ERROR_POSIX_Unknown;
	}
}

FCFILEDEF FcError_t FcFile(FcFile_t* pFile, const _TCHAR* pFileName) {
	if (!pFile || !pFileName) {
		return FCFILE_ERROR_FUNCTIONPARAMETER;
	}

	memset(pFile, 0, sizeof(FcFile_t));
	pFile->fd = -1;

	pFile->fd = open(pFileName, O_RDONLY);
	if (pFile->fd == -1) {
		return FcFile_MapPosixError(errno);
	}

	struct stat sb;
	if (fstat(pFile->fd, &sb) == -1) {
		int err = errno;
		close(pFile->fd);
		pFile->fd = -1;
		return FcFile_MapPosixError(err);
	}

	if (!S_ISREG(sb.st_mode)) {
		close(pFile->fd);
		pFile->fd = -1;

		if (S_ISDIR(sb.st_mode))  return FCFILE_ERROR_POSIX_Directory;
		if (S_ISLNK(sb.st_mode))  return FCFILE_ERROR_POSIX_Symlink;
		if (S_ISFIFO(sb.st_mode)) return FCFILE_ERROR_POSIX_FIFO_PIPE;
		if (S_ISBLK(sb.st_mode))  return FCFILE_ERROR_POSIX_BlockDevice;
		if (S_ISCHR(sb.st_mode))  return FCFILE_ERROR_POSIX_CharacterDevice;
		if (S_ISSOCK(sb.st_mode)) return FCFILE_ERROR_POSIX_Socket;

		return FCFILE_ERROR_POSIX_Unknown;
	}

	if (sb.st_size == 0) {
		close(pFile->fd);
		pFile->fd = -1;
		return FCFILE_ERROR_THEFILEWASNOTOPENED;
	}

	pFile->mSize = (size_t)sb.st_size;

	pFile->memory.ptr = mmap(
		NULL,
		pFile->mSize,
		PROT_READ,
		MAP_SHARED,
		pFile->fd,
		0
	);

	if (pFile->memory.ptr == MAP_FAILED) {
		int err = errno;
		pFile->memory.ptr = NULL;
		close(pFile->fd);
		pFile->fd = -1;

		if (err == ENOMEM) return FCFILE_ERROR_OOM;
		return FcFile_MapPosixError(err);
	}

	return FCFILE_ERROR_NOERROR;
}

FCFILEDEF void FcFile_Free(FcFile_t* pFile) {
	if (!pFile) return;

	if (pFile->memory.ptr) {
		munmap(pFile->memory.ptr, pFile->mSize);
		pFile->memory.ptr = NULL;
	}
	if (pFile->fd != -1) {
		if (close(pFile->fd) == -1) {
		}
		pFile->fd = -1;
	}
	pFile->mSize = 0;
}

#endif

FCFILEDEF const char* FcFile_GetErrorString(FcError_t errorCode) {
	switch ((FcFie_Error_e)errorCode) {
	case FCFILE_ERROR_NOERROR:
		return "FCFILE_NO_ERROR: Операция завершена успешно.";
	case FCFILE_ERROR_POSIX_EACCES:
		return "FCFILE_POSIX_EACCES: Отказано в доступе. Недостаточно прав для чтения файла.";
	case FCFILE_ERROR_POSIX_EDQUOT:
		return "FCFILE_POSIX_EDQUOT: Превышена дисковая квота пользователя.";
	case FCFILE_ERROR_POSIX_EFAULT:
		return "FCFILE_POSIX_EFAULT: Ошибка сегментации (Bad Address) при обращении к ядру.";
	case FCFILE_ERROR_POSIX_EINVAL:
		return "FCFILE_POSIX_EINVAL: Передан некорректный аргумент системному вызову.";
	case FCFILE_ERROR_POSIX_ELOOP:
		return "FCFILE_POSIX_ELOOP: Обнаружена циклическая ссылка (слишком много символьных ссылок).";
	case FCFILE_ERROR_POSIX_EMLINK:
		return "FCFILE_POSIX_EMLINK: Превышено максимальное количество жестких ссылок на файл.";
	case FCFILE_ERROR_POSIX_ENAMETOOLONG:
		return "FCFILE_ERROR_POSIX_ENAMETOOLONG: Путь к файлу превышает лимит длины ОС.";
	case FCFILE_ERROR_POSIX_ENOENT:
		return "FCFILE_ERROR_POSIX_ENOENT: Файл не найден. Проверьте правильность указанного пути.";
	case FCFILE_ERROR_POSIX_ENOMEM:
		return "FCFILE_ERROR_POSIX_ENOMEM: Недостаточно памяти ядра (ОС) для выполнения операции.";
	case FCFILE_ERROR_POSIX_ENOSPC:
		return "FCFILE_ERROR_POSIX_ENOSPC: На физическом устройстве отсутствует свободное место.";
	case FCFILE_ERROR_POSIX_ENOTDIR:
		return "FCFILE_ERROR_POSIX_ENOTDIR: Один из компонентов указанного пути не является директорией.";
	case FCFILE_ERROR_POSIX_EPERM:
		return "FCFILE_ERROR_POSIX_EPERM: Операция отклонена (Operation Not Permitted).";
	case FCFILE_ERROR_POSIX_EROFS:
		return "FCFILE_ERROR_POSIX_EROFS: Попытка записи на файловую систему, доступную только для чтения.";
	case FCFILE_ERROR_POSIX_EBADF:
		return "FCFILE_ERROR_POSIX_EBADF: Неверный системный дескриптор файла.";
	case FCFILE_ERROR_POSIX_BlockDevice:
		return "FCFILE_OBJECT_BLOCK_DEVICE: Указанный путь ведет на блочное устройство (монтируемый диск).";
	case FCFILE_ERROR_POSIX_CharacterDevice:
		return "FCFILE_OBJECT_CHARACTER_DEVICE: Указанный путь ведет на знаковые устройства ввода-вывода.";
	case FCFILE_ERROR_POSIX_Directory:
		return "FCFILE_OBJECT_DIRECTORY: Указанный путь является папкой (директорией), а не файлом шрифта.";
	case FCFILE_ERROR_POSIX_FIFO_PIPE:
		return "FCFILE_OBJECT_FIFO_PIPE: Указанный путь ведет в именованный канал (Pipe).";
	case FCFILE_ERROR_POSIX_Symlink:
		return "FCFILE_OBJECT_SYMLINK: Указанный путь ведет на битую или некорректную символьную ссылку.";
	case FCFILE_ERROR_POSIX_RegularFile:
		return "FCFILE_OBJECT_REGULAR_FILE: Объект является стандартным файлом.";
	case FCFILE_ERROR_POSIX_Socket:
		return "FCFILE_OBJECT_SOCKET: Указанный путь ведет на сетевой UNIX-сокет.";
	case FCFILE_ERROR_POSIX_Unknown:
		return "FCFILE_OBJECT_UNKNOWN: Тип объекта файловой системы не определен или заблокирован.";
	case FCFILE_ERROR_FUNCTIONPARAMETER:
		return "FCFILE_INVALID_PARAMETER: В функцию передан пустой указатель (NULL) или невалидный аргумент.";
	case FCFILE_ERROR_THEFILEWASNOTOPENED:
		return "FCFILE_NOT_OPENED: Файл существует, но пуст (размер 0 байт) или заблокирован монопольным доступом.";
	case FCFILE_ERROR_FSEEKERROR:
		return "FCFILE_FSEEK_ERROR: Ошибка позиционирования указателя чтения (fseek).";
	case FCFILE_ERROR_FTELLERROR:
		return "FCFILE_FTELL_ERROR: Ошибка запроса текущей позиции потока (ftell).";
	case FCFILE_ERROR_OOM:
		return "FCFILE_OUT_OF_MEMORY: Нехватка виртуального адресного пространства для проецирования буфера.";
	case FCFILE_ERROR_FREADERROR:
		return "FCFILE_FREAD_ERROR: Сбой физического чтения секторов данных с диска.";
	case FCFILE_ERROR_FCLOSE:
		return "FCFILE_FCLOSE_ERROR: Критическая ошибка закрытия дескриптора или сброса буферов на диск.";
	case FCFILE_ERROR_FWRITE:
		return "FCFILE_FWRITE_ERROR: Сбой физической записи секторов данных на диск.";
	case FCFILE_ERROR_WINAPI_EXISTS:
		return "FCFILE_WINAPI_EXISTS: Операция отклонена подсистемой Windows, так как объект уже существует.";
	case FCFILE_ERROR_WINAPI_PATH_NOT_FOUND:
		return "FCFILE_WINAPI_PATH_NOT_FOUND: Сетевой или системный путь Windows не существует.";
	case FCFILE_ERROR_WINAPI_UNKNOWN:
		return "FCFILE_WINAPI_UNKNOWN: Неизвестная системная ошибка Windows API. Сверьтесь с GetLastError().";

	default:
		return "FCFILE_CRITICAL_UNKNOWN: Неизвестный, недокументированный код ошибки подсистемы.";
	}
}

FCFILEDEF void FcFile_Reader_Init(FcFile_Reader_t* pReader, const FcFile_t* pFile) {
	if (!pReader || !pFile || !pFile->memory.ptr8 || pFile->mSize == 0) {
		if (pReader) memset(pReader, 0, sizeof(FcFile_Reader_t));
		return;
	}
	pReader->mStart = pFile->memory.ptr8;
	pReader->mCurrent = pFile->memory.ptr8;
	pReader->mEnd = pFile->memory.ptr8 + pFile->mSize;
}

FCFILEDEF void FcFile_Reader_SkipWhitespace(FcFile_Reader_t* pReader) {
	while (pReader->mCurrent < pReader->mEnd) {
		uint8_t c = *pReader->mCurrent;
		if (c == ' ' || c == '\t' || c == '\r' || c == '\n') {
			pReader->mCurrent++;
		}
		else {
			break;
		}
	}
}

FCFILEDEF int32_t FcFile_Reader_getInteger(FcFile_Reader_t* pReader) {
	if (!pReader || pReader->mCurrent >= pReader->mEnd) {
		return 0;
	}

	FcFile_Reader_SkipWhitespace(pReader);

	if (pReader->mCurrent >= pReader->mEnd) return 0;

	int32_t sign = 1;
	if (*pReader->mCurrent == '-') {
		sign = -1;
		pReader->mCurrent++;
	}
	else if (*pReader->mCurrent == '+') {
		pReader->mCurrent++;
	}

	int32_t result = 0;
	bool hasDigits = false;

	while (pReader->mCurrent < pReader->mEnd) {
		uint8_t c = *pReader->mCurrent;
		if (c >= '0' && c <= '9') {
			if (result > (INT32_MAX - (c - '0')) / 10) {
				result = (sign == 1) ? INT32_MAX : INT32_MIN;
				while (pReader->mCurrent < pReader->mEnd && *pReader->mCurrent >= '0' && *pReader->mCurrent <= '9') {
					pReader->mCurrent++;
				}
				return result;
			}
			result = result * 10 + (c - '0');
			hasDigits = true;
			pReader->mCurrent++;
		}
		else {
			break;
		}
	}

	return hasDigits ? (result * sign) : 0;
}

FCFILEDEF float FcFile_Reader_getFloat(FcFile_Reader_t* pReader) {
	if (!pReader || pReader->mCurrent >= pReader->mEnd) {
		return 0.0f;
	}

	FcFile_Reader_SkipWhitespace(pReader);

	if (pReader->mCurrent >= pReader->mEnd) return 0.0f;

	float sign = 1.0f;
	if (*pReader->mCurrent == '-') {
		sign = -1.0f;
		pReader->mCurrent++;
	}
	else if (*pReader->mCurrent == '+') {
		pReader->mCurrent++;
	}

	float value = 0.0f;
	bool hasDigits = false;

	while (pReader->mCurrent < pReader->mEnd) {
		uint8_t c = *pReader->mCurrent;
		if (c >= '0' && c <= '9') {
			value = value * 10.0f + (float)(c - '0');
			hasDigits = true;
			pReader->mCurrent++;
		}
		else {
			break;
		}
	}

	if (pReader->mCurrent < pReader->mEnd && *pReader->mCurrent == '.') {
		pReader->mCurrent++; 
		float weight = 0.1f;

		while (pReader->mCurrent < pReader->mEnd) {
			uint8_t c = *pReader->mCurrent;
			if (c >= '0' && c <= '9') {
				value += (float)(c - '0') * weight;
				weight *= 0.1f;
				hasDigits = true;
				pReader->mCurrent++;
			}
			else {
				break;
			}
		}
	}

	return hasDigits ? (value * sign) : 0.0f;
}

FCFILEDEF bool FcFile_Reader_StringNULL(const FcFile_Reader_t* pReader) {
	if (!pReader || pReader->mCurrent >= pReader->mEnd) {
		return true; 
	}
	return (*pReader->mCurrent == '\0');
}

FCFILEDEF bool FcFile_Reader_compEqualString(const FcFile_Reader_t* pReader, const char* pTargetStr) {
	if (!pReader || !pTargetStr || pReader->mCurrent >= pReader->mEnd) {
		return false;
	}

	const uint8_t* pScan = pReader->mCurrent;
	size_t i = 0;

	while (pTargetStr[i] != '\0') {
		if (pScan >= pReader->mEnd) {
			return false;
		}
		if (*pScan != (uint8_t)pTargetStr[i]) {
			return false;
		}
		pScan++;
		i++;
	}

	return true;
}

FCFILEDEF size_t FcFile_Reader_getOffset(const FcFile_Reader_t* pReader) {
	if (!pReader || !pReader->mStart || !pReader->mCurrent) {
		return 0;
	}
	return (size_t)(pReader->mCurrent - pReader->mStart);
}

FCFILEDEF void FcFile_Reader_inc(FcFile_Reader_t* pReader) {
	if (!pReader || pReader->mCurrent >= pReader->mEnd) {
		return;
	}
	pReader->mCurrent++;
}

#endif //__FCFILE_H__
