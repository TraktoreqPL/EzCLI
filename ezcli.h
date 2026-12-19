#ifndef EZCLI_H
#define EZCLI_H

#ifdef __cplusplus
extern "C" {
#endif

#if __STDC_VERSION__ >= 202311L || defined(__cplusplus)
#define BOOL bool
#define TRUE true
#define FALSE false

#elif __STDC_VERSION__ >= 199902L
#define BOOL _Bool
#define TRUE 1
#define FALSE 0

#else
#define BOOL int
#define TRUE 1
#define FALSE 0
 
#endif



#if __STDC_VERSION__ >= 202311L || __cplusplus >= 201703L
#define NODISCARD [[nodiscard]]

#elif defined(__has_attribute)
#if __has_attribute(warn_unused_result)
#define NODISCARD __attribute__((warn_unused_result))
#endif

#else
#define NODISCARD

#endif



#if defined(__has_attribute)
#if __has_attribute(pure)
#define PURE __attribute__((pure))
#endif

#else
#define PURE

#endif



#if __STDC_VERSION__ >= 202311L || __cplusplus >= 201103L
#define NULLPTR nullptr

#else
#define NULLPTR NULL

#endif



#include <ctype.h>
#include <string.h>

NODISCARD PURE static inline BOOL exist_sf(const char flag, const int argc, const char *const *const argv) {
	size_t i;
	size_t l;
	size_t j;

	if (!isalpha((unsigned char)flag))
		return FALSE;
	if (argc <= 0)
		return FALSE;
	if (argv == NULLPTR)
		return FALSE;
	if (argv[argc] != NULLPTR)
		return FALSE;
	for (i = 1; i < (size_t)argc; i++) {
		if (argv[i] == NULLPTR)
			return FALSE;

		l = strlen(argv[i]);

		if (l == 0)
			continue;
		
		if (!strcmp(argv[i], "--"))
			return FALSE;

		if (l >= 2)
			if (argv[i][0] == '-' && argv[i][1] != '-')
				for (j = 1; j < l; j++)
					if (argv[i][j] == flag)
						return TRUE;
	}

	return FALSE;
}

NODISCARD PURE static inline BOOL exist_lf(const char *const flag, const int argc, const char *const *const argv) {
	size_t i;
	size_t l;
	size_t fl;

	if (flag == NULLPTR)
		return FALSE;
	fl = strlen(flag);
	if (fl == 0)
		return FALSE;
	for (i = 0; i < fl; i++)
		if (!isalpha((unsigned char)flag[i]))
			return FALSE;
	if (argc <= 0)
		return FALSE;
	if (argv == NULLPTR)
		return FALSE;
	if (argv[argc] != NULLPTR)
		return FALSE;
	for (i = 1; i < (size_t)argc; i++) {
		if (argv[i] == NULLPTR)
			return FALSE;

		l = strlen(argv[i]);

		if (l == 0)
			continue;

		if (!strcmp(argv[i], "--"))
			return FALSE;

		if (l >= fl + 2)
			if (argv[i][0] == '-' && argv[i][1] == '-')
				if (!strncmp(argv[i] + 2, flag, fl))
					if (argv[i][fl + 2] == '\0' || argv[i][fl + 2] == '=')
						return TRUE;
	}

	return FALSE;
}

#undef BOOL
#undef TRUE
#undef FALSE
#undef NODISCARD
#undef PURE
#undef NULLPTR

#ifdef __cplusplus
}
#endif

#endif
