
#include <stdlib.h>
#include <stdio.h>
#include <assert.h>
#include <math.h>
#include <string.h>
#include <ctype.h>
#include <time.h>
#include <unistd.h>

#include "tree.h"

int __IsLeaf(node_t * node_ptr);
int __IsSubtree(node_t * node_ptr);
long __PathlenRecusrive(node_t * node_ptr, int depth);
node_t * __LocateNode(node_t * Root, tree_key_t Key, int * compcount);
node_t * __RemoveWeakestLink(node_t * Node);
node_t * __LocateLeftmostNode(node_t * node_ptr);
node_t * __LocateSuccessorNode(node_t * node_ptr, tree_key_t Key, int * compcount);
void __ValidateTreeRecursive(node_t * Root);
int __ReturnHeight(node_t * Root);
void __PrintLevel(node_t * Node, int level);
void __LevelOrderTraversal(node_t * Root);

tree_t * tree_construct(void)
{
    tree_t * new_tree_ptr = (tree_t *)calloc(1, sizeof(tree_t));
    return new_tree_ptr;
}

void tree_destruct(tree_t * tree_ptr)
{
    while (tree_ptr->root != NULL)
    {
        data_t * uprooted_data = tree_remove(tree_ptr, tree_ptr->root->KeyVal);
        free(uprooted_data);
    }

    free(tree_ptr);
}

data_t * tree_remove(tree_t * tree_ptr, tree_key_t Key)
{
    assert(Key >= 0); // Testing purposes.
    assert(tree_ptr != NULL);


    if ((tree_ptr->root == NULL) && (tree_ptr->num_keys_in_tree <= 0))
    {
        return NULL;
    }
    else
    {
        int compcount = 0;
        node_t * RoverNode = __LocateNode(tree_ptr->root, Key, &compcount);
        if (RoverNode == NULL)
        {
            return NULL;
        }
        else
        {
            data_t * ReturnData = RoverNode->NodeData;
            
            node_t * NewRootPtr = __LocateSuccessorNode(tree_ptr->root, Key, &compcount);
            tree_ptr->num_recent_compares = compcount;

            tree_ptr->root = NewRootPtr;
            --tree_ptr->num_keys_in_tree;
            return ReturnData;
        }
    }
}



int tree_size(tree_t * tree_ptr)
{
    assert(tree_ptr != NULL);
    return tree_ptr->num_keys_in_tree;
}


int tree_stats(tree_t * tree_ptr)
{
    assert(tree_ptr != NULL);
    
    int ncompares = tree_ptr->num_recent_compares;
    tree_ptr->num_recent_compares = 0;
    
    return ncompares;
}


int tree_level(tree_t * tree_ptr, tree_key_t Key)
{

    assert(Key >= 0); // Testing purposes
    assert(tree_ptr != NULL);
    
    int levelcounter = 0;
    node_t * CurrentNode = tree_ptr->root;

    while (CurrentNode != NULL)
    {
        if (CurrentNode->KeyVal == Key)
        {
            tree_ptr->num_recent_compares++;
            return levelcounter;
        }
        else if (Key < CurrentNode->KeyVal)
        {
            tree_ptr->num_recent_compares  += 2;
            CurrentNode = CurrentNode->LeftNode;
        }
        else
        {
            tree_ptr->num_recent_compares  += 2;
            CurrentNode = CurrentNode->RightNode;
        }

        levelcounter++;
    }


    return levelcounter;
}


int tree_insert(tree_t * tree_ptr, tree_key_t Key, data_t * DataPointer)
{

    assert(Key >= 0); // For testing purposes.
    assert(tree_ptr != NULL);
    assert(DataPointer != NULL);
    int foundflag = 0;

    if(tree_ptr->root == NULL)
    {

        node_t * new_node_ptr = (node_t *)calloc(1, sizeof(node_t));
        new_node_ptr->NodeData = DataPointer;
        new_node_ptr->KeyVal = Key;

        tree_ptr->root = new_node_ptr;
        foundflag = 1;
    }
    else
    {
        node_t * search_node_ptr = tree_ptr->root;
        int breakflag = FALSE;

        while(breakflag == FALSE)
        {
            if (search_node_ptr->KeyVal > Key)
            {
                tree_ptr->num_recent_compares++;
                if (search_node_ptr->LeftNode == NULL)
                {
                    // Insert here
                    node_t * new_node_ptr = (node_t *)calloc(1, sizeof(node_t));
                    new_node_ptr->NodeData = DataPointer;
                    new_node_ptr->KeyVal = Key;

                    search_node_ptr->LeftNode = new_node_ptr;
                    foundflag = 1;
                    breakflag = TRUE;
                }
                else
                {
                    // Keep searching
                    search_node_ptr = search_node_ptr->LeftNode;
                }
            }
            else if (search_node_ptr->KeyVal < Key)
            {
                tree_ptr->num_recent_compares++;
                if (search_node_ptr->RightNode == NULL)
                {
                    // Insert here
                    node_t * new_node_ptr = (node_t *)calloc(1, sizeof(node_t));
                    new_node_ptr->NodeData = DataPointer;
                    new_node_ptr->KeyVal = Key;
                    
                    search_node_ptr->RightNode = new_node_ptr;
                    foundflag = 1;
                    breakflag = TRUE;
                }
                else
                {
                    // Keep searching
                    search_node_ptr = search_node_ptr->RightNode;
                }
            }
            else
            {
                tree_ptr->num_recent_compares++;
                
                // Replace here

                free(search_node_ptr->NodeData);
                search_node_ptr->NodeData = DataPointer;

                foundflag = 0;
                breakflag = TRUE;
            }

        }
    }

    tree_ptr->num_keys_in_tree += foundflag;
    return foundflag;
}


data_t * tree_search(tree_t * tree_ptr, tree_key_t Key)
{

    assert(Key >= 0); // For testing purposes.
    assert(tree_ptr != NULL);

    int compcount = 0;
    node_t * RoverNode = __LocateNode(tree_ptr->root, Key, &compcount);
    tree_ptr->num_recent_compares = compcount;
    if (RoverNode == NULL)
        return NULL;
    else
        return RoverNode->NodeData;
}


long tree_internal_path_len(tree_t * tree_ptr)
{
    assert(tree_ptr != NULL);
    return __PathlenRecusrive(tree_ptr->root, 0);
}



/* ===== PRIVATE METHODS ===== */

int __ReturnHeight(node_t * Root)
{
    if (Root == NULL)
        return 0;
    else
    {
        int lheight = __ReturnHeight(Root->LeftNode);
        int rheight = __ReturnHeight(Root->RightNode);

        if (lheight > rheight)
            return lheight + 1;
        else
            return rheight + 1;
    }
}

node_t * __LocateNode(node_t * Root, tree_key_t Key, int * compcount)
{
    if (Root == NULL)
    {
        return NULL;
    }
    else
    {
        if (Key == Root->KeyVal)
        {
            *compcount += 1;
            return Root;
        }
        else if (Key < Root->KeyVal)
        {
            *compcount += 2;
            return __LocateNode(Root->LeftNode, Key, compcount);
        }
        else
        {
            *compcount += 2;
            return __LocateNode(Root->RightNode, Key, compcount);
        }
    }
}

node_t * __RemoveWeakestLink(node_t * Node)
{
    if (Node == NULL)
        return NULL;

    if (Node->LeftNode == NULL)
    {
        node_t * RightNode = Node->RightNode;
        free(Node);
        return RightNode;
    }

    Node->LeftNode = __RemoveWeakestLink(Node->LeftNode);
    return Node;
}

node_t * __LocateSuccessorNode(node_t * Root, tree_key_t Key, int * compcount)
{

    if(Root == NULL) return NULL;

    if(Key < Root->KeyVal)
    {
        *compcount += 1;
        Root->LeftNode = __LocateSuccessorNode(Root->LeftNode, Key, compcount);
    }
    else if (Key > Root->KeyVal)
    {
        *compcount += 2;
        Root->RightNode = __LocateSuccessorNode(Root->RightNode, Key, compcount);
    }
    else
    {
        *compcount += 2;
        if (Root->LeftNode == NULL && Root->RightNode == NULL)
        {
            free(Root);
            return NULL;
        }
        else if (Root->LeftNode == NULL)
        {
            node_t * RightNode = Root->RightNode;
            free(Root);
            return RightNode;
        }
        else if (Root->RightNode == NULL)
        {
            node_t * LeftNode = Root->LeftNode;
            free(Root);
            return LeftNode;
        }

        node_t * CrownedRoot = __LocateLeftmostNode(Root->RightNode);
        Root->KeyVal = CrownedRoot->KeyVal;
        Root->NodeData = CrownedRoot->NodeData;
        Root->RightNode = __RemoveWeakestLink(Root->RightNode);
    }

    return Root;
}

node_t * __LocateLeftmostNode(node_t * ThePrince)
{
    while (ThePrince->LeftNode != NULL)
        ThePrince = ThePrince->LeftNode;
    
    return ThePrince;
}


long __PathlenRecusrive(node_t * node_ptr, int depth)
{

    if (node_ptr == NULL)
    {
        return 0;
    }
    else
    {
        return (depth + __PathlenRecusrive(node_ptr->RightNode, depth + 1) + __PathlenRecusrive(node_ptr->LeftNode, depth + 1));
    }
    
}


int __IsSubtree(node_t * node_ptr)
{
    if ((node_ptr->LeftNode != NULL) || (node_ptr->RightNode != NULL))
    {
        return TRUE;
    }
    else
    {
        return FALSE;
    }
}


int __IsLeaf(node_t * node_ptr)
{
    if(node_ptr == NULL) return TRUE;

    if ((node_ptr->LeftNode == NULL) && (node_ptr->RightNode == NULL))
    {
        return TRUE;
    }
    else
    {
        return FALSE;
    }
}

void tree_debug_validate(tree_t * tree_ptr)
{
    __ValidateTreeRecursive(tree_ptr->root);
}


void __ValidateTreeRecursive(node_t * Root)
{
    if (Root != NULL)
    {
        if (Root->LeftNode != NULL)
        {
            assert(Root->LeftNode->KeyVal < Root->KeyVal);
            __ValidateTreeRecursive(Root->LeftNode);
        }
        
        if (Root->RightNode != NULL)
        {
            assert(Root->RightNode->KeyVal > Root->KeyVal);
            __ValidateTreeRecursive(Root->RightNode);
        }

    }
}

void tree_debug_print_tree(tree_t *tree_ptr)
{
    if (tree_ptr == NULL)
    {
        printf("Tree pointer is NULL\n");
        return;
    }

    printf("\n=== PRINT DEBUG ===\n");
    printf("Number of keys: %d\n", tree_ptr->num_keys_in_tree);
    printf("Tree structure:\n");

    if (tree_ptr->root == NULL)
        printf("  (empty tree)\n");
    else
        __LevelOrderTraversal(tree_ptr->root);

    printf("=====================================\n\n");
}

void __PrintLevel(node_t * Node, int level)
{
    if (Node == NULL)
        printf(" ■");
    else if (level == 0)
        printf(" %d", Node->KeyVal);
    else
    {
        __PrintLevel(Node->LeftNode, level - 1);
        __PrintLevel(Node->RightNode, level - 1);
    }
}

void __LevelOrderTraversal(node_t * Root)
{
    if (Root == NULL)
        return;
    else
    {
        int height = __ReturnHeight(Root);
        for (int i = 0; i < height; i++)
        {
            printf("Level %d: ", i);
            __PrintLevel(Root, i);
            printf("\n");
        }
    }
}