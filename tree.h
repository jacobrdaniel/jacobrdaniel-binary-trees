
typedef int tree_key_t;
typedef int data_t;

#define TRUE 1
#define FALSE 0

# define LEFT 'L'
# define RIGHT 'R'

typedef struct NodeTag
{
    
    tree_key_t KeyVal;
    data_t * NodeData;
    
    struct NodeTag * LeftNode;
    struct NodeTag * RightNode;

} node_t;


typedef struct TreeTag
{
    
    node_t * root;
    int num_keys_in_tree;
    int num_recent_compares;

} tree_t;


/* ==== MAIN INTERFACE ==== */


/*
Create the header block for the tree. Initialize the root pointer to null. The num_keys_in_tree
stores the current number of keys in the tree. The num_recent_key_comparisons stores the
number of key comparisons during the most recent search, insert, or remove. Use Standish’s
definitions for the number of comparisons even if your implementation is slightly different. That
is, there is one comparison to determine if the key is found at the current level and if the key is
not found one more comparison to determine if the next step is to the left or right. Do not count
checks for null pointers.
*/
tree_t * tree_construct(void);

/*
Free all items stored in the tree including the memory block with the data and the
node_in_tree_t structure. Also frees the header block.
*/
void tree_destruct(tree_t * tree_ptr);



/*
Insert the memory block pointed to by DataPointer into the tree with the associated key. The
function must return 0 if the key is already in the tree (in which case the data memory block is
replaced). The function must return 1 if the key was not already in the tree but was instead added
to the tree.
*/
int tree_insert(tree_t * tree_ptr, tree_key_t Key, data_t * DataPointer);


/*
Remove the item in the tree with the matching key. Return the pointer to the data memory block
and free the node_in_tree_t memory block. If the key is not found in the tree, return NULL.
*/
data_t * tree_remove (tree_t * tree_ptr, tree_key_t Key);

/*
Find the tree element with the matching key and return a pointer to the data block that is stored in
this node in the tree. If the key is not found in the tree then return NULL
*/
data_t * tree_search (tree_t * tree_ptr, tree_key_t Key);

/*
Find the tree element with the matching key and return the level number in the tree where the key
is found. Recall that the key in the root node is at level zero. If the key is not found in the tree
then return the level number where the key would have been found (that is, in the spot where it
would have been inserted with your insert function
*/
int tree_level (tree_t * tree_ptr, tree_key_t Key);


// Return the number of keys in the tree
int tree_size(tree_t * tree_ptr);

// Return the number of comparisons made during the last call of
// tree_insert, tree_remove, and tree_search
int tree_stats (tree_t * tree_ptr);

// Return tree's internal path length
long tree_internal_path_len(tree_t * tree_ptr);


/* ==== TESTING FUNCTIONS ==== */
void tree_debug_print_tree(tree_t * tree_ptr);
void tree_debug_validate(tree_t * tree_ptr);