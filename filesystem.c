/*******************************************************
 * CS 2130 Homework 8
 * Fall 2025 - Simplified File System 
 *
 * Computing ID: YOURID
 * Sources: Cite your sources, including any GenAI
 *          usage.  (See syllabus for full details)
 *******************************************************/

//TODO: Remember to add include statement here. 
#include "filesystem.h"
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
dir_node *create_dir(const char *name){
        if (name == NULL){
        return NULL;}

        else{
        dir_node newNode; //create the node on the stack
        dir_node *newNode_pointer = malloc(sizeof(dir_node)); //allocate memory for new node
                if (newNode_pointer == NULL){
                return NULL;} //handle allocation failure

        newNode.name = strdup(name); //reference the node by given name
        newNode.parent = NULL;
        newNode.next = NULL;
        newNode.subdirs = NULL;
        newNode.files = NULL;

        *newNode_pointer = newNode; //place the new node in the allocated memory
        return newNode_pointer;
}}

dir_node *root_dir(void *node){
        if (node == NULL){    //edge case for when node is null
        return NULL;}
        else{
	dir_node *curr = ((dir_node*)node)->parent; //create reference pointer to climb through parent pointers
	if(curr == NULL){ //if original node was root_dir
		return (dir_node*) node;}
	while(curr->parent != NULL){ //climb through parent pointers
	curr = curr->parent;
	}
	return curr; //return root_dir
}}



file_node *first_file(dir_node *dir) {
 if (dir == NULL){return NULL;}
//not needed: file_node **pointer = dir->files;
file_node *pointer = dir->files; //creates ref pointer to file pointer
return pointer;
	
}
file_node *last_file(dir_node *dir) {
    if (dir == NULL) {
        return NULL;
    }

    file_node *curr = dir->files;

    // no are files in this directory
    if (curr == NULL) {
        return NULL;
    }

    // walk to the last file in the linked list
    while (curr->next != NULL) {
        curr = curr->next;
    }

    return curr;
}



unsigned long dir_entries(dir_node *dir) {
    if (dir == NULL) {
        return 0;
    }

    unsigned long count = 0;

    // Count subdirectories
    dir_node *d = dir->subdirs;
    while (d != NULL) {
        count++;
        d = d->next;
    }

    // Count files
    file_node *f = dir->files;
    while (f != NULL) {
        count++;
        f = f->next;
    }

    return count;
}

file_node *find_file(dir_node *dir, const char *name) {
    if (dir == NULL || name == NULL) {
        return NULL;
    }

    file_node *curr = dir->files;

    while (curr != NULL) {
        if (curr->name != NULL && strcmp(curr->name, name) == 0) {
            return curr;   // found the file
        }
        curr = curr->next;
    }

    return NULL;  // no match found
}
dir_node *find_dir(dir_node *dir, const char *name) {
    if (dir == NULL || name == NULL) {
        return NULL;
    }

    dir_node *curr = dir->subdirs;

    while (curr != NULL) {
        if (curr->name != NULL && strcmp(curr->name, name) == 0) {
            return curr;   // found matching subdirectory
        }
        curr = curr->next;
    }

    return NULL;  // no subdirectory with the given name
}


file_node *remove_file(dir_node *dir, file_node *file) {
    if (dir == NULL || file == NULL) {
        return NULL;
    }

    file_node *head = dir->files;

    // Case 1: file is the first node in the list
    if (head == file) {
        dir->files = file->next;   // update head
        file_node *next = file->next; 
        free(file);
        return next;               // node that now occupies the position
    }

    // Case 2: file is somewhere after the head
    file_node *prev = head;

    while (prev != NULL && prev->next != file) {
        prev = prev->next;
    }

    // If prev == NULL or prev->next != file, file wasn't found in the list
    if (prev == NULL || prev->next != file) {
        return NULL;  // File not found in this directory
    }

    // unlink file
    prev->next = file->next;

    file_node *replacement = file->next;
    free(file);

    return replacement; // node that takes its place (may be NULL)
}

dir_node *remove_dir(dir_node *dir, dir_node *subdir) {
    if (dir == NULL || subdir == NULL) {
        return NULL;
    }

    // Find subdir in dir->subdirs, keeping track of previous
    dir_node *prev = NULL;
    dir_node *curr = dir->subdirs;

    while (curr != NULL && curr != subdir) {
        prev = curr;
        curr = curr->next;
    }

    // subdir not found under this dir
    if (curr == NULL) {
        return NULL;
    }

    // Node that will now occupy this position in the list
    dir_node *replacement = curr->next;

    // Unlink subdir from the subdirs list
    if (prev == NULL) {
        // subdir was the head
        dir->subdirs = curr->next;
    } else {
        prev->next = curr->next;
    }

    // ----- Move subdir's subdirectories to end of dir->subdirs -----
    if (curr->subdirs != NULL) {
        // Fix parent pointers
        dir_node *child = curr->subdirs;
        while (child != NULL) {
            child->parent = dir;
            child = child->next;
        }

        if (dir->subdirs == NULL) {
            // dir had no other subdirs
            dir->subdirs = curr->subdirs;
        } else {
            // Append at end of existing subdirs
            dir_node *tail = dir->subdirs;
            while (tail->next != NULL) {
                tail = tail->next;
            }
            tail->next = curr->subdirs;
        }

        curr->subdirs = NULL;  // no longer owned by curr
    }

    // ----- Move subdir's files to end of dir->files -----
    if (curr->files != NULL) {
        // Fix parent pointers
        file_node *f = curr->files;
        while (f != NULL) {
            f->parent = dir;
            f = f->next;
        }

        if (dir->files == NULL) {
            dir->files = curr->files;
        } else {
            file_node *ftail = dir->files;
            while (ftail->next != NULL) {
                ftail = ftail->next;
            }
            ftail->next = curr->files;
        }

        curr->files = NULL;  // no longer owned by curr
    }

    // Free the directory's name (from strdup) and the dir node itself
    free((char *)curr->name);   // cast to char* since name is const char*
    free(curr);

    return replacement;
}


file_node *insert_file(dir_node *dir, const char *name, int size, const char *after) {
    if (dir == NULL || name == NULL) {
        return NULL;
    }

    // Allocate the new file node
    file_node *new_file = malloc(sizeof(file_node));
    if (new_file == NULL) {
        return NULL;  // allocation failure
    }

    new_file->name = strdup(name);
    if (new_file->name == NULL) {
        free(new_file);
        return NULL;  // strdup failure
    }

    new_file->size   = size;
    new_file->parent = dir;
    new_file->next   = NULL;

    // Case 1: insert at head if 'after' is NULL
    if (after == NULL) {
        new_file->next = dir->files;
        dir->files = new_file;
        return new_file;
    }

    // Case 2: 'after' is not NULL → search for it
    file_node *curr = dir->files;
    file_node *last = NULL;

    while (curr != NULL) {
        if (curr->name != NULL && strcmp(curr->name, after) == 0) {
            // Insert immediately after 'curr'
            new_file->next = curr->next;
            curr->next = new_file;
            return new_file;
        }
        last = curr;
        curr = curr->next;
    }

    // If we get here, no file with name 'after' was found:
    // insert at the end of the list.
    if (last == NULL) {
        // List was empty
        dir->files = new_file;
    } else {
        last->next = new_file;
    }

    return new_file;
}

dir_node *insert_dir(dir_node *dir, const char *name, const char *after) {
    if (dir == NULL || name == NULL) {
        return NULL;
    }

    // Allocate and initialize the new directory node
    dir_node *newdir = malloc(sizeof(dir_node));
    if (newdir == NULL) {
        return NULL;  // allocation failure
    }

    newdir->name = strdup(name);
    if (newdir->name == NULL) {
        free(newdir);
        return NULL;  // strdup failure
    }

    newdir->parent  = dir;
    newdir->next    = NULL;
    newdir->subdirs = NULL;
    newdir->files   = NULL;

    // Case 1: insert at head if 'after' is NULL
    if (after == NULL) {
        newdir->next = dir->subdirs;
        dir->subdirs = newdir;
        return newdir;
    }

    // Case 2: 'after' is not NULL → search for matching subdir name
    dir_node *curr = dir->subdirs;
    dir_node *last = NULL;

    while (curr != NULL) {
        if (curr->name != NULL && strcmp(curr->name, after) == 0) {
            // Insert immediately after 'curr'
            newdir->next = curr->next;
            curr->next = newdir;
            return newdir;
        }
        last = curr;
        curr = curr->next;
    }

    // If no matching 'after' name was found, insert at end
    if (last == NULL) {
        // subdir list was empty
        dir->subdirs = newdir;
    } else {
        last->next = newdir;
    }

    return newdir;
}


// The following function has been provided for you
void directory_list(dir_node *root, int indent) {
  // Stop if the root is null (nowhere to go)
  if (root == NULL)
    return;

  // If indent is 0, we need to start at 4 for correct indentation
  if (!indent)
    indent = 4;
  
  // Print the current directory node
  printf("%*s %s (%ld entries)\n", indent, "-(D)", root->name, dir_entries(root));

  // Recursively print the subdirectories and their contents
  indent += 4;
  for (dir_node *i = root->subdirs; i != NULL; i = i->next) {
    directory_list(i, indent);
  }

  // Print out the files (no recursion needed)
  for (file_node *i = root->files; i != NULL; i = i->next) {
    printf("%*s %s (%d bytes)\n", indent, "-(F)", i->name, i->size);
  }
}

// Test your code in main
int main(int argc, const char *argv[]) {

  //TODO: test your code more than this
  dir_node *d = create_dir("Top");
 
  dir_node *fd = insert_dir(d, "First Dir", NULL);
  dir_node *sd = insert_dir(d, "Second Dir", "First Dir"); 

  insert_file(d, "First File", 42, NULL);
  insert_file(fd, "Second File", 67, NULL);
  insert_file(fd, "Third File", 21, "Second File");
  insert_file(sd, "Fourth File", 0, NULL);

  // print the directory listing starting at the root for sd
  directory_list(root_dir(sd), 0);

  return 0;
}
