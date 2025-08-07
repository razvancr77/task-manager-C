#ifndef FILE_H
#define FILE_H

#include "tasks.h"

int save_to_file(TASK *v,int n,const char *path);
int load_from_file(TASK **v,int *n,int *capacitate,const char *path);

#endif
