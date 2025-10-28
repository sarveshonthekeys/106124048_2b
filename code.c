#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <math.h>

typedef struct node {
    struct node *l;
    struct node *r;
} node;

node* buildtree(int *arr, int n) {
    if (n == 0 || arr[0] == 0) return NULL;
    node **queue = (node**)malloc(n * sizeof(node*));
    node *root = (node*)malloc(sizeof(node));
    root->l = root->r = NULL;
    queue[0] = root;

    int front = 0, back = 1;
    for (int i = 1; i < n; i += 2) {
        node *curr = queue[front++];
        if (i < n && arr[i] == 1) {
            curr->l = (node*)malloc(sizeof(node));
            curr->l->l = curr->l->r = NULL;
            queue[back++] = curr->l;
        }
        if (i + 1 < n && arr[i + 1] == 1) {
            curr->r = (node*)malloc(sizeof(node));
            curr->r->l = curr->r->r = NULL;
            queue[back++] = curr->r;
        }
    }
    free(queue);
    return root;
}

int cameras = 0;

// dfs function to decide where to place phones in the tree
// returns 0 if node is not covered, 1 if covered, 2 if has phone
int dfs(node* root) {
    if (!root) return 1;

    int l = dfs(root->l);
    int r = dfs(root->r);

    // if any child not covered, place phone here
    if (l == 0 || r == 0) { 
        cameras++;
        return 2; 
    }
    // if child has phone, current node is covered
    if (l == 2 || r == 2)
        return 1;

    // else node is not covered
    return 0;
}

int minphones(node* root) {
    cameras = 0;
    if (dfs(root) == 0) cameras++;
    return cameras;
}

bool isprime(int n) {
    if (n < 2) return false;
    for (int i = 2; i * i <= n; i++)
        if (n % i == 0) return false;
    return true;
}

void generateprimes(int m, int *primes) {
    int count = 0, num = 2;
    while (count < m) {
        if (isprime(num)) primes[count++] = num;
        num++;
    }
}

// count number of phone pairs whose xor value is outside range
int countpairsoutsiderange(int *primes, int m, int l, int r) {
    int count = 0;
    // check all possible pairs of phones
    for (int i = 0; i < m; i++) {
        for (int j = i + 1; j < m; j++) {
            int x = primes[i] ^ primes[j];
            // if xor value not in range increase count
            if (x < l || x > r) count++;
        }
    }
    return count;
}

int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;

    int *arr = (int*)malloc(n * sizeof(int));
    for (int i = 0; i < n; i++) scanf("%d", &arr[i]);

    node *root = buildtree(arr, n);
    int m = minphones(root);

    int l, r;
    if (scanf("%d %d", &l, &r) == 2) {
        int *primes = (int*)malloc(m * sizeof(int));
        generateprimes(m, primes);
        // count pairs of phones with xor outside range
        int x = countpairsoutsiderange(primes, m, l, r);
        printf("%d\n%d\n", m, x);
        free(primes);
    } else {
        printf("%d\n", m);
    }

    free(arr);
    return 0;
}

