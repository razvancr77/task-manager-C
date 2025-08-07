#ifndef SECONDARY_H
#define SECONDARY_H

#include "tasks.h"


void afisare(TASK *v,int n,DATA today);
void listare_id(TASK *v,int n);
STATE expired(TASK *task,DATA today);
void afisare_expirate(TASK *v,int n,DATA today);
void sort_by_priority(TASK *v,int n);
void sort_by_deadline(TASK *v,int n);
void actualizare_exp(TASK *v,int n,DATA today);
void scrie_txt(TASK *v,int n,DATA today);

#endif
