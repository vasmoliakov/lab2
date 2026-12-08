#include "avlset.h"
#include <stdlib.h>

typedef struct Node {
    int key;
    int height; // у листа 1
    struct Node *left;
    struct Node *right;
} Node;

struct AvlSet {
    Node *root;
};

Node *node_new(int key) {
    Node *node = malloc(sizeof(*node));
    if (node == NULL)
        return NULL;
    node->key = key;
    node->height = 1;
    node->left = NULL;
    node->right = NULL;
    return node;
}

int node_height(const Node *node) {
    if (node == NULL)
        return 0;
    return node->height;
}

int max_int(int a, int b) {
    if (a > b)
        return a;
    return b;
}

void update_height(Node *node) {
    node->height = 1 + max_int(node_height(node->left), node_height(node->right));
}

// >0 перевес слева, <0 справа
int get_balance(const Node *node) {
    return node_height(node->left) - node_height(node->right);
}

Node *rotate_right(Node *node) {
    Node *left = node->left;
    node->left = left->right;
    left->right = node;
    update_height(node);
    update_height(left);
    return left;
}

Node *rotate_left(Node *node) {
    Node *right = node->right;
    node->right = right->left;
    right->left = node;
    update_height(node);
    update_height(right);
    return right;
}

Node *rebalance(Node *node) {
    update_height(node);
    int balance = get_balance(node);

    if (balance > 1) {
        if (get_balance(node->left) < 0) // излом
            node->left = rotate_left(node->left);
        return rotate_right(node);
    }
    if (balance < -1) {
        if (get_balance(node->right) > 0) // тут тоже
            node->right = rotate_right(node->right);
        return rotate_left(node);
    }
    return node;
}

Node *node_insert(Node *node, int key) {
    if (node == NULL)
        return node_new(key);

    if (key < node->key)
        node->left = node_insert(node->left, key);
    else if (key > node->key)
        node->right = node_insert(node->right, key);
    else
        return node; // уже есть

    return rebalance(node);
}

Node *find_min(Node *node) {
    while (node->left != NULL)
        node = node->left;
    return node;
}

// тут максимум один ребенок
Node *remove_node(Node *node) {
    Node *child = node->left;
    if (child == NULL)
        child = node->right;
    free(node);
    return child;
}

Node *node_delete(Node *node, int key) {
    if (node == NULL)
        return NULL;

    if (key < node->key) {
        node->left = node_delete(node->left, key);
    } else if (key > node->key) {
        node->right = node_delete(node->right, key);
    } else if (node->left == NULL || node->right == NULL) {
        return remove_node(node);
    } else {
        Node *min_right = find_min(node->right); // два ребенка, берем минимум справа
        node->key = min_right->key;
        node->right = node_delete(node->right, node->key);
    }
    return rebalance(node);
}

void node_free_all(Node *node) {
    if (node == NULL)
        return;
    node_free_all(node->left);
    node_free_all(node->right);
    free(node);
}

AvlSet *avlset_create(void) {
    return calloc(1, sizeof(AvlSet));
}

void avlset_clear(AvlSet *set) {
    if (set == NULL)
        return;
    node_free_all(set->root);
    set->root = NULL;
}

void avlset_destroy(AvlSet *set) {
    if (set == NULL)
        return;
    avlset_clear(set);
    free(set);
}

void avlset_insert(AvlSet *set, int32_t key) {
    if (set == NULL)
        return;
    set->root = node_insert(set->root, key);
}

void avlset_delete(AvlSet *set, int32_t key) {
    if (set == NULL)
        return;
    set->root = node_delete(set->root, key);
}

bool avlset_exists(const AvlSet *set, int32_t key) {
    if (set == NULL)
        return 0;
    const Node *node = set->root;
    while (node != NULL) {
        if (key == node->key)
            return 1;
        if (key < node->key)
            node = node->left;
        else
            node = node->right;
    }
    return 0;
}

bool avlset_next(const AvlSet *set, int32_t key, int32_t *result) {
    if (set == NULL || result == NULL)
        return 0;
    int found = 0;
    const Node *node = set->root;
    while (node != NULL) {
        if (node->key > key) {
            *result = node->key;
            found = 1;
            node = node->left;
        } else {
            node = node->right;
        }
    }
    return found;
}

bool avlset_prev(const AvlSet *set, int32_t key, int32_t *result) {
    if (set == NULL || result == NULL)
        return 0;
    int found = 0;
    const Node *node = set->root;
    while (node != NULL) {
        if (node->key < key) {
            *result = node->key;
            found = 1;
            node = node->right;
        } else {
            node = node->left;
        }
    }
    return found;
}

// дальше на 8+, не делал
bool avlset_kth(const AvlSet *set, uint32_t k, int32_t *result) {
    (void)set;
    (void)k;
    (void)result;
    return 0;
}

uint32_t avlset_rank(const AvlSet *set, int32_t key) {
    (void)set;
    (void)key;
    return 0;
}

uint32_t avlset_range_count(const AvlSet *set, int32_t left, int32_t right) {
    (void)set;
    (void)left;
    (void)right;
    return 0;
}

int64_t avlset_range_sum(const AvlSet *set, int32_t left, int32_t right) {
    (void)set;
    (void)left;
    (void)right;
    return 0;
}

void avlset_delete_range(AvlSet *set, int32_t left, int32_t right) {
    (void)set;
    (void)left;
    (void)right;
}
