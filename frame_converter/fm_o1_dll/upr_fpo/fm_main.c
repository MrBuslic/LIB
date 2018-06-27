/*
 * ФМ СПО-БО, Процедура вызова Управляющей программы обработки
 * $Revision: 1.5 $
 *
 */

#include <stdio.h>
#include <string.h>

#ifdef _AVTONOM_RUN

void UPR(void *Data4view, char *film_path_arg, char *film_path_arg_2,
	char *dcim_path_arg, char *dcim_path_arg_2);

int
main(int argc, char *argv[ ])
{
    char *film_path = NULL, *dcim_path = NULL;
    char *film_path_2 = NULL, *dcim_path_2 = NULL;

    if (argc > 1)
        film_path = argv[1];
    if (argc == 3 && strstr(argv[2], "dcim") != NULL)
        dcim_path = argv[2];
    else if (argc > 2)
        film_path_2 = argv[2];
    if (argc > 3)
        dcim_path = argv[3];
    if (argc > 4)
        dcim_path_2 = argv[4];

    UPR((void *)0, film_path, film_path_2, dcim_path, dcim_path_2);

    return 0;
}
#else
int lib_main(int argc, char *argv[ ]);

int
main(int argc, char *argv[ ])
{
    return lib_main(argc, argv);
}
#endif
