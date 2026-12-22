// Lista duplamente ligada e ordenada

// aqui tem apenas as operações insert e getValues (nova assinatura), outras operações ver listas_d.c
//
/*
 * OBS: O chamador é responsável por liberar o ponteiro retornado com free()
 * para gerenciar a memória corretamente. Neste exercício, o free() foi omitido
 * de propósito, pois o foco está em outros pontos (o gerenciamento/liberação
 * é abordado em outros exercícios; ver listas.c ou listas_d.c -> remove e clean).
 */

#include <stdio.h>
#include <stdlib.h>

typedef struct node {
  int value;
  struct node *next;
  struct node *before;
} node;

typedef struct list {
  node *start;
  node *end;
  int size;
} list;

int insert(int value, list *l);
int *getValues(list *l);

int main(){
  list *l = malloc(sizeof(list));

  if (l == NULL) return 1;

  l->start = NULL;
  l->end = NULL;
  l->size = 0;

  insert(30, l);
  insert(10, l);
  insert(20, l);
  insert(40, l);
  insert(20, l);
  insert(05, l);

  int *values = getValues(l);

  if(values != NULL){
    for (int i = 0; i < 6;i++) {
      printf("%i\n", values[i]);
    }

    free(values);
  }

  return 0;
}

int insert(int value, list *l){
  if(l == NULL) return 1;

  node *new_node = malloc(sizeof(node));

  if(new_node == NULL) return 1;

  node *curr = l->start;
  node *next = NULL;
  node *before = NULL;

  new_node->value = value;
  new_node->next = NULL;
  new_node->before = NULL;

  if(l->size == 0){
    l->start = new_node;
    l->end = new_node;
    l->size++;

    return 0;
  }

  while (curr != NULL) {
    next = curr->next;
    before = curr->before;

    if(value <= curr->value){
      new_node->next = curr;
      new_node->before = before;

      curr->before = new_node;

      if(before != NULL){
        before->next = new_node;
      }

      if (before == NULL) {
        l->start = new_node;
      }

      l->size++;

      return 0;
    } else if(next == NULL){
      new_node->before = curr;
      curr->next = new_node;

      l->end = new_node;

      l->size++;

      return 0;
    }

    curr = next;
  }

  return 0;
}

int *getValues(list *l){
  if (l == NULL) return NULL;

  const int size = l->size;

  if (size == 0) return NULL;

  int i = 0;

  int *values = malloc(sizeof(*values) * (size_t)size);

  if (values == NULL) return NULL;

  node *curr = l->start;

  while (i < size) {
    values[i] = curr->value;

    curr = curr->next;

    i++;
  }

  return values;
}
