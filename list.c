// list/list.c
// 
// Implementation for linked list.
//
// <Author>

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "list.h"

list_t *list_alloc() { 
  list_t* mylist =  (list_t *) malloc(sizeof(list_t)); 
  mylist->head = NULL;
  return mylist;
}

void list_free(list_t *l) {
  if (l == NULL) return;
  
  node_t *current = l->head;
  while (current != NULL) {
    node_t *next = current->next;
    free(current);
    current = next;
  }
  free(l);
}

void list_print(list_t *l) {
  if (l == NULL) {
    printf("List is NULL\n");
    return;
  }
  
  node_t *current = l->head;
  if (current == NULL) {
    printf("List is empty\n");
    return;
  }
  
  while (current != NULL) {
    printf("%d", current->value);
    if (current->next != NULL) {
      printf(" -> ");
    }
    current = current->next;
  }
  printf(" -> NULL\n");
}

char * listToString(list_t *l) {
  char* buf = (char *) malloc(sizeof(char) * 10024);
  char tbuf[20];
  
  // Initialize buffer to empty string
  buf[0] = '\0';

	node_t* curr = l->head;
  while (curr != NULL) {
    sprintf(tbuf, "%d->", curr->value);
    curr = curr->next;
    strcat(buf, tbuf);
  }
  strcat(buf, "NULL");
  return buf;
}

int list_length(list_t *l) {
  if (l == NULL) return 0;
  
  int count = 0;
  node_t *current = l->head;
  while (current != NULL) {
    count++;
    current = current->next;
  }
  return count;
}

void list_add_to_back(list_t *l, elem value) {
  if (l == NULL) return;
  
  node_t *new_node = getNode(value);
  
  if (l->head == NULL) {
    l->head = new_node;
  } else {
    node_t *current = l->head;
    while (current->next != NULL) {
      current = current->next;
    }
    current->next = new_node;
  }
}
void list_add_to_front(list_t *l, elem value) {
     node_t *cur_node = (node_t *) getNode(value);

     /* Insert to front */
     node_t *head = l->head;  // get head of list

     cur_node->next = head;
     l->head = cur_node;
}

node_t * getNode(elem value) {
  node_t *mynode;

  mynode = (node_t *) malloc(sizeof(node_t));
  mynode->value = value;
  mynode->next = NULL;

  return mynode;
}

void list_add_at_index(list_t *l, elem value, int index) {
  if (l == NULL || index < 1) return;
  
  if (index == 1) {
    list_add_to_front(l, value);
    return;
  }
  
  node_t *new_node = getNode(value);
  node_t *current = l->head;
  
  for (int i = 1; i < index - 1 && current != NULL; i++) {
    current = current->next;
  }
  
  if (current != NULL) {
    new_node->next = current->next;
    current->next = new_node;
  } else {
    // Index is beyond the end of the list, add to back
    list_add_to_back(l, value);
  }
}

elem list_remove_from_back(list_t *l) {
  if (l == NULL || l->head == NULL) return -1;
  
  if (l->head->next == NULL) {
    // Only one element
    elem value = l->head->value;
    free(l->head);
    l->head = NULL;
    return value;
  }
  
  node_t *current = l->head;
  while (current->next->next != NULL) {
    current = current->next;
  }
  
  elem value = current->next->value;
  free(current->next);
  current->next = NULL;
  return value;
}
elem list_remove_from_front(list_t *l) {
  if (l == NULL || l->head == NULL) return -1;
  
  node_t *temp = l->head;
  elem value = temp->value;
  l->head = l->head->next;
  free(temp);
  return value;
}
elem list_remove_at_index(list_t *l, int index) {
  if (l == NULL || l->head == NULL || index < 1) return -1;
  
  if (index == 1) {
    return list_remove_from_front(l);
  }
  
  node_t *current = l->head;
  for (int i = 1; i < index - 1 && current != NULL; i++) {
    current = current->next;
  }
  
  if (current == NULL || current->next == NULL) {
    return -1; // Index out of bounds
  }
  
  node_t *temp = current->next;
  elem value = temp->value;
  current->next = temp->next;
  free(temp);
  return value;
}

bool list_is_in(list_t *l, elem value) {
  if (l == NULL) return false;
  
  node_t *current = l->head;
  while (current != NULL) {
    if (current->value == value) {
      return true;
    }
    current = current->next;
  }
  return false;
}
elem list_get_elem_at(list_t *l, int index) {
  if (l == NULL || l->head == NULL || index < 1) return -1;
  
  node_t *current = l->head;
  for (int i = 1; i < index && current != NULL; i++) {
    current = current->next;
  }
  
  if (current == NULL) return -1;
  return current->value;
}
int list_get_index_of(list_t *l, elem value) {
  if (l == NULL) return -1;
  
  int index = 1;
  node_t *current = l->head;
  
  while (current != NULL) {
    if (current->value == value) {
      return index;
    }
    current = current->next;
    index++;
  }
  return -1;
}

