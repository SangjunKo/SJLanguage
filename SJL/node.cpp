#include "node.h"

void Node::bridge(Node* c) {
    Size++;
    child.push_back(c);
}