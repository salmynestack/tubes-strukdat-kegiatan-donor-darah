#ifndef BSTREE_H_INCLUDED
#define BSTREE_H_INCLUDED

#include "multilist.h"

struct Node { adrPendonor info; Node *left; Node *right; };
typedef Node *adrNode;

adrNode alokasiNode(adrPendonor P);
void dealokasiNode(adrNode &N);
int keyNode(adrNode N);
void insertNode(adrNode &root, adrPendonor P);
adrNode findNode(adrNode root, int key);
adrNode findNodePendonor(adrNode root, int key, const char id[]);
void deleteNode(adrNode &root, int key, const char id[], int &kasus);
void updateNode(adrNode &root, adrPendonor P, int keyBaru, int &kasus);
adrNode findMin(adrNode root);
adrNode findMax(adrNode root);
int tinggiTree(adrNode root);
int jumlahNode(adrNode root);
void printInorder(adrNode root);
void printPreorder(adrNode root);
void printPostorder(adrNode root);
void printTree(adrNode root, int level);
void tampilSemuaNodeKey(adrNode root, int key);
void tampilJalurPencarian(adrNode root, int key);
void dealokasiTree(adrNode &root);

#endif
