

#include <string.h>
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>

#define MAX_STR_LEN 1024

#ifndef MAT_SIZE
#define MAT_SIZE 3 // A small graph
#endif

typedef struct user_struct
{
  char name[MAX_STR_LEN];
  struct friend_node_struct *friends;
  struct brand_node_struct *brands;
  bool visited;
} User;

typedef struct friend_node_struct
{
  User *user;
  struct friend_node_struct *next;
} FriendNode;

typedef struct brand_node_struct
{
  char brand_name[MAX_STR_LEN];
  struct brand_node_struct *next;
} BrandNode;

FriendNode *allUsers = NULL;

int brand_adjacency_matrix[MAT_SIZE][MAT_SIZE];
char brand_names[MAT_SIZE][MAX_STR_LEN];

/**
 * Given the head to a FriendNode linked list, returns true if a
 * given user's name exists in the list. Returns false otherwise.
 */
bool in_friend_list(FriendNode *head, User *node)
{
  for (FriendNode *cur = head; cur != NULL; cur = cur->next)
  {
    if (strcmp(cur->user->name, node->name) == 0)
    {
      return true;
    }
  }
  return false;
}

/**
 * Given the head to a BrandNode linked list, returns true if a
 * given brand's name exists in the list. Returns false otherwise.
 */
bool in_brand_list(BrandNode *head, char *name)
{
  for (BrandNode *cur = head; cur != NULL; cur = cur->next)
  {
    if (strcmp(cur->brand_name, name) == 0)
    {
      return true;
    }
  }
  return false;
}

/**
 * Given the head to a FriendNode linked list, inserts a given user
 * into the linked list and returns the head of the new linked list.
 * The insertion is done in alphabetical order. If the user already
 * exists, no modifications are made and the list is returned as is.
 */
FriendNode *insert_into_friend_list(FriendNode *head, User *node)
{
  if (node == NULL)
    return head;

  if (in_friend_list(head, node))
  {
    printf("User already in list\n");
    return head;
  }

  FriendNode *fn = calloc(1, sizeof(FriendNode));
  fn->user = node;
  fn->next = NULL;

  if (head == NULL)
    return fn;

  if (strcmp(head->user->name, node->name) > 0)
  {
    fn->next = head;
    return fn;
  }

  FriendNode *cur;
  for (cur = head; cur->next != NULL && strcmp(cur->next->user->name, node->name) < 0;
       cur = cur->next)
    ;

  fn->next = cur->next;
  cur->next = fn;

  return head;
}

/**
 * Given the head to a BrandNode linked list, inserts a given brand into
 * the linked list and returns the head of the new linked list. The
 * insertion is done in alphabetical order. If the brand already exists,
 * no modifications are made and the list is returned as is.
 */
BrandNode *insert_into_brand_list(BrandNode *head, char *node)
{
  if (node == NULL)
    return head;

  if (in_brand_list(head, node))
  {
    printf("Brand already in list\n");
    return head;
  }

  BrandNode *fn = calloc(1, sizeof(BrandNode));
  strcpy(fn->brand_name, node);
  fn->next = NULL;

  if (head == NULL)
    return fn;

  if (strcmp(head->brand_name, node) > 0)
  {
    fn->next = head;
    return fn;
  }

  BrandNode *cur;
  for (cur = head; cur->next != NULL && strcmp(cur->next->brand_name, node) < 0;
       cur = cur->next)
    ;

  fn->next = cur->next;
  cur->next = fn;

  return head;
}

/**
 * Given the head to a FriendNode linked list, removes a given user from
 * the linked list and returns the head of the new linked list. If the user
 * does not exist, no modifications are made and the list is returned as is.
 */
FriendNode *delete_from_friend_list(FriendNode *head, User *node)
{
  if (node == NULL)
    return head;

  if (!in_friend_list(head, node))
  {
    printf("User not in list\n");
    return head;
  }

  if (strcmp(head->user->name, node->name) == 0)
  {
    FriendNode *temp = head->next;
    free(head);
    return temp;
  }

  FriendNode *cur;
  for (cur = head; cur->next->user != node; cur = cur->next)
    ;

  FriendNode *temp = cur->next;
  cur->next = temp->next;
  free(temp);

  return head;
}

/**
 * Given the head to a BrandNode linked list, removes a given brand from
 * the linked list and returns the head of the new linked list. If the brand
 * does not exist, no modifications are made and the list is returned as is.
 */
BrandNode *delete_from_brand_list(BrandNode *head, char *node)
{
  if (node == NULL)
    return head;

  if (!in_brand_list(head, node))
  {
    printf("Brand not in list\n");
    return head;
  }

  if (strcmp(head->brand_name, node) == 0)
  {
    BrandNode *temp = head->next;
    free(head);
    return temp;
  }

  BrandNode *cur;
  for (cur = head; strcmp(cur->next->brand_name, node) != 0; cur = cur->next)
    ;

  BrandNode *temp = cur->next;
  cur->next = temp->next;
  free(temp);

  return head;
}

/**
 * Given a user, prints their name, friends, and liked brands.
 */
void print_user_data(User *user)
{
  printf("User name: %s\n", user->name);

  printf("Friends:\n");
  for (FriendNode *f = user->friends; f != NULL; f = f->next)
  {
    printf("   %s\n", f->user->name);
  }

  printf("Brands:\n");
  for (BrandNode *b = user->brands; b != NULL; b = b->next)
  {
    printf("   %s\n", b->brand_name);
  }
}

/**
 * Given a brand, returns the index of the brand inside the brand_names array.
 * If it doesn't exist in the array, return -1
 */
int get_brand_index(char *name)
{
  for (int i = 0; i < MAT_SIZE; i++)
  {
    if (strcmp(brand_names[i], name) == 0)
    {
      return i;
    }
  }

  printf("Brand '%s' not found\n", name);
  return -1; // Not found
}

/**
 * Given a brand, prints their name, index (inside the brand_names
 * array), and the names of other similar brands.
 */
void print_brand_data(char *brand_name)
{
  int idx = get_brand_index(brand_name);
  if (idx < 0)
  {
    printf("Brand '%s' not in the list.\n", brand_name);
    return;
  }

  printf("Brand name: %s\n", brand_name);
  printf("Brand idx: %d\n", idx);

  printf("Similar brands:\n");
  for (int i = 0; i < MAT_SIZE; i++)
  {
    if (brand_adjacency_matrix[idx][i] == 1 && strcmp(brand_names[i], "") != 0)
    {
      printf("   %s\n", brand_names[i]);
    }
  }
}

/**
 * Read from a given file and populate a the brand list and brand matrix.
 **/
void populate_brand_matrix(char *file_name)
{
  // Read the file
  char buff[MAX_STR_LEN];
  FILE *f = fopen(file_name, "r");
  fscanf(f, "%s", buff);
  char *line = buff;
  // Load up the brand_names matrix
  for (int i = 0; i < MAT_SIZE; i++)
  {
    if (i == MAT_SIZE - 1)
    {
      strcpy(brand_names[i], line);
      break;
    }
    int index = strchr(line, ',') - line;
    strncpy(brand_names[i], line, index);
    line = strchr(line, ',') + sizeof(char);
  }
  // Load up the brand_adjacency_matrix
  for (int x = 0; x < MAT_SIZE; x++)
  {
    fscanf(f, "%s", buff);
    for (int y = 0; y < MAT_SIZE; y++)
    {
      int value = (int)buff[y * 2];
      if (value == 48)
      {
        value = 0;
      }
      else
      {
        value = 1;
      }
      brand_adjacency_matrix[x][y] = value;
    }
  }
}

User *find_user_by_name(const char *name)
{
  if (!name)
    return NULL;

  for (FriendNode *cur = allUsers; cur != NULL; cur = cur->next)
  {
    if (strcmp(cur->user->name, name) == 0)
    {
      return cur->user;
    }
  }
  return NULL;
}

/**
 * TODO: Complete this function
 * Creates and returns a user.
 */
User *create_user(char *name)
{
  if (!name)
    return NULL;
  if (find_user_by_name(name))
  {
    printf("User already exists\n");
    return NULL;
  }
  User *new_user = calloc(1, sizeof(User));
  if (!new_user)
    return NULL;

  strncpy(new_user->name, name, MAX_STR_LEN - 1);
  new_user->name[MAX_STR_LEN - 1] = '\0';
  new_user->friends = NULL;
  new_user->brands = NULL;
  new_user->visited = false;

  allUsers = insert_into_friend_list(allUsers, new_user);
  return new_user;
}

/**
 * TODO: Complete this function
 * Deletes a given user.
 */
int delete_user(User *user)
{

  if (!user || in_friend_list(allUsers, user) == false)
    return -1;

  else
  {
    allUsers = delete_from_friend_list(allUsers, user);

    for (FriendNode *cur = allUsers; cur != NULL; cur = cur->next)
    {
      if (in_friend_list(cur->user->friends, user))
      {
        cur->user->friends = delete_from_friend_list(cur->user->friends, user);
      }
    }

    FriendNode *temp = user->friends;
    while (temp)
    {
      FriendNode *tmp = temp;
      temp = temp->next;
      free(tmp);
    }

    BrandNode *temp2 = user->brands;
    while (temp2)
    {
      BrandNode *tmp = temp2;
      temp2 = temp2->next;
      free(tmp);
    }

    free(user);
    return 0;
  }
}

/**
 * TODO: Complete this function
 * Create a friendship between user and friend.
 */
int add_friend(User *user, User *friend)
{
  if (!user || !friend)
  {
    return -1;
  }
  if (user == friend)
  {
    return -1; // cannot friend yourself
  }
  if (in_friend_list(user->friends, friend) ||
      in_friend_list(friend->friends, user))
  {
    return -1;
  }

  user->friends = insert_into_friend_list(user->friends, friend);
  friend->friends = insert_into_friend_list(friend->friends, user);
  return 0;
}

/**
 * TODO: Complete this function
 * Removes a friendship between user and friend.
 */
int remove_friend(User *user, User *friend)
{
  if (!user || !friend)
  {
    return -1;
  }
  if (!in_friend_list(user->friends, friend) || !in_friend_list(friend->friends, user))
  {
    return -1;
  }
  user->friends = delete_from_friend_list(user->friends, friend);
  friend->friends = delete_from_friend_list(friend->friends, user);
  return 0;
}

/**
 * TODO: Complete this function
 * Creates a follow relationship, the user follows the brand.
 */
int follow_brand(User *user, char *brand_name)
{

  if (!user || !brand_name)
    return -1;

  if (get_brand_index(brand_name) < 0)
    return -1;

  if (in_brand_list(user->brands, brand_name))
    return -1;

  user->brands = insert_into_brand_list(user->brands, brand_name);
  return 0;
}

/**
 * TODO: Complete this function
 * Removes a follow relationship, the user unfollows the brand.
 */
int unfollow_brand(User *user, char *brand_name)
{
  if (get_brand_index(brand_name) < 0 || !user || !brand_name)
    return -1;

  if (!in_brand_list(user->brands, brand_name))
  {
    return -1;
  }
  user->brands = delete_from_brand_list(user->brands, brand_name);
  return 0;
}

/**
 * TODO: Complete this function
 * Return the number of mutual friends between two users.
 */
int get_mutual_friends(User *a, User *b)
{
  if (!a || !b)
    return -1;

  int mutual = 0;
  FriendNode *temp = a->friends;
  while (temp)
  {
    if (in_friend_list(b->friends, temp->user))
    {
      mutual++;
    }
    temp = temp->next;
  }
  return mutual;
}

/**
 * TODO: Complete this function
 * A degree of connection is the number of steps it takes to get from
 * one user to another. Returns a non-negative integer representing
 * the degrees of connection between two users.
 */

int get_degrees_of_connection(User *a, User *b)
{
  if (!a || !b)
    return -1;
  if (a == b)
    return 0;
  if (in_friend_list(a->friends, b) || in_friend_list(b->friends, a))
    return 1;
  int k = 0;
  for (FriendNode *cur = allUsers; cur; cur = cur->next)
  {
    cur->user->visited = false;
    k++;
  }
  User **queue = (User **)calloc(k, sizeof(User *));
  int *dist = (int *)calloc(k, sizeof(int));
  int head = 0, tail = 0;
  if (!queue || !dist)
  {
    printf("Alloc. Fail");
    return -1;
  }
  a->visited = true;
  queue[tail] = a;
  dist[tail] = 0;
  tail++;
  while (head < tail)
  {
    User *u = queue[head];
    int d = dist[head];
    head++;

    if (u == b)
    {
      free(queue);
      free(dist);
      return d;
    }

    for (FriendNode *f = u->friends; f; f = f->next)
    {
      if (!(f->user->visited))
      {
        f->user->visited = true;
        dist[tail] = d + 1;
        queue[tail] = f->user;
        tail++;
      }
    }
  }

  free(queue);
  free(dist);
  return -1;
}

/**
 * TODO: Complete this function
 * Marks two brands as similar.
 */
void connect_similar_brands(char *brandNameA, char *brandNameB)
{
  if (!brandNameA || !brandNameB)
    return;
  if (strcmp(brandNameA, brandNameB) == 0)
    return;

  if (get_brand_index(brandNameA) < 0 || get_brand_index(brandNameB) < 0)
    return;

  brand_adjacency_matrix[get_brand_index(brandNameA)][get_brand_index(brandNameB)] = 1;
  brand_adjacency_matrix[get_brand_index(brandNameB)][get_brand_index(brandNameA)] = 1;
}

/**
 * TODO: Complete this function
 * Returns a suggested friend for the given user.
 */
User *get_suggested_friend(User *user)
{
  if (!user)
    return NULL;

  User *final_per = NULL;
  int max_Mutual = -1;

  for (FriendNode *cur = allUsers; cur != NULL; cur = cur->next)
  {
    User *cand = cur->user;

    if (cand == user || in_friend_list(user->friends, cand))
      continue;

    int mutual = 0;
    for (BrandNode *b = user->brands; b != NULL; b = b->next)
    {
      if (in_brand_list(cand->brands, b->brand_name))
        mutual++;
    }

    if (final_per == NULL || mutual > max_Mutual || (mutual == max_Mutual && strcmp(cand->name, final_per->name) > 0))
    {
      final_per = cand;
      max_Mutual = mutual;
    }
  }
  return final_per;
}

/**
 * TODO: Complete this function
 * Adds n suggested friends for the given user.
 * Returns how many friends were successfully followed.
 */
int add_suggested_friends(User *user, int n)
{
  if (!user || n <= 0)
    return 0;

  int added = 0;

  for (int i = 0; i < n; i++)
  {
    User *suggested = get_suggested_friend(user);
    if (!suggested)
      break;

    if (add_friend(user, suggested) == 0)
    {
      added++;
    }
  }

  return added;
}

/**
 * TODO: Complete this function
 * Follows n suggested brands for the given user.
 * Returns how many brands were successfully followed.
 */
int follow_suggested_brands(User *user, int n)
{
  if (!user || n <= 0)
    return 0;

  int followed_idxs[MAT_SIZE], f_count = 0;
  for (BrandNode *b = user->brands; b; b = b->next)
  {
    int idx = get_brand_index(b->brand_name);
    if (idx >= 0)
    {
      followed_idxs[f_count++] = idx;
    }
  }

  int score[MAT_SIZE];
  for (int i = 0; i < MAT_SIZE; i++)
  {
    if (brand_names[i][0] == '\0' ||
        in_brand_list(user->brands, brand_names[i]))
    {
      score[i] = -1;
      continue;
    }
    int s = 0;
    for (int j = 0; j < f_count; j++)
    {
      if (brand_adjacency_matrix[i][followed_idxs[j]] == 1)
      {
        s++;
      }
    }
    score[i] = s;
  }

  int used[MAT_SIZE] = {0};
  int added = 0;

  for (int k = 0; k < n; k++)
  {
    int best = -1;
    for (int i = 0; i < MAT_SIZE; i++)
    {
      if (score[i] < 0 || used[i])
        continue;
      if (best < 0 ||
          score[i] > score[best] ||
          (score[i] == score[best] &&
           strcmp(brand_names[i], brand_names[best]) > 0))
      {
        best = i;
      }
    }
    if (best < 0)
      break;

    used[best] = 1;

    user->brands = insert_into_brand_list(user->brands, brand_names[best]);
    added++;
  }
  return added;
}
