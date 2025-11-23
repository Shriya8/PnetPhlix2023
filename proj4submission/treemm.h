#ifndef TREEMULTIMAP_INCLUDED
#define TREEMULTIMAP_INCLUDED

#include "User.h"
#include "treemm.h"
#include <iostream>

template <typename KeyType, typename ValueType>
class TreeMultimap
{
  public:
    class Iterator
    {
      public:
        Iterator()
        {
            values=nullptr;
            pos=-1;
            // Replace this line with correct code.
        }
        
        Iterator(std::vector<ValueType>* v){
            values=v;
            if (v==nullptr){
               // std::cout<<"BAD ACCESS"<<std::endl;
                pos=-1;
                return;
            }
           
            pos=0;
        }
        
        
      

        ValueType& get_value() const
        {
           
            return values->at(pos);
        }

        bool is_valid() const
        {
            //check if an attribute of iterator makes it invalid
            if (values==nullptr) return false;
            if (pos>=values->size() || pos<0) return false;
            return true;
            
            
        }

        void advance()
        {
           
            pos++;
        
        }

      private:
        std::vector<ValueType>* values;
        //typename std::vector<ValueType>::iterator current;
        int pos;
    };

    TreeMultimap()
    {
        root=nullptr;
    }

    ~TreeMultimap()
    {
        deleteNodes(root);
    }

    void insert(const KeyType& key, const ValueType& value)
    {
        //if root doesn't exist, create it
        if (root==nullptr) {
            root= new Node(key,value);
            root->values.push_back(value);
            return;
        }
        
        Node* traverser=root;
        while (traverser!=nullptr){
            
            if (key==traverser->key) {
                //if node exists already, add value to the vector of values
                traverser->values.push_back(value);
                //std::cout<<"PUSHED BACK: "<<key<<" "<<value<<std::endl;
                
                return;
            }
            
            if (key<traverser->key){
                //travel to the current Node's left if it exists, else create a new Node to the left
                if (traverser->left!=nullptr){
                    traverser=traverser->left;
                }else{
                    Node* newOne=new Node(key,value);
                    traverser->left=newOne;
                }
            }else{
                //travel to the current Node's right if it exists, else create a new Node to the right
                if (traverser->right!=nullptr){
                    traverser=traverser->right;
                }else{
                    Node* newOne=new Node(key,value);
                    traverser->right=newOne;
                }
            }
            
            
         
        }
        // Replace this line with correct code.
    }

    Iterator find(const KeyType& key) const
    {
        if (root==nullptr) return nullptr;
        
        Node* traverser=root;
        while (traverser!=nullptr){
            //we found the key
            if (key==traverser->key){
               // std::cout<<"GOT HREE";
                return Iterator(&traverser->values);
            }
            
            //search the child nodes
            if (key<traverser->key){
                traverser=traverser->left;
            }else{
                traverser=traverser->right;
            }
        }
        
        return Iterator();  // Replace this line with correct code.
    }
    
    
  private:
    
    struct Node{
        Node();
        Node(KeyType k, ValueType value){
            key=k;
            //values.push_back(value);
            left=nullptr;
            right=nullptr;
        }
    
        KeyType key;
        std::vector<ValueType> values;
        
        Node* left;
        Node *right;
        
    };
    Node* root;
    
    void deleteNodes(Node* root){
        if (root==nullptr) return;
        //delete children nodes then parent node
        deleteNodes(root->left);
        deleteNodes(root->right);
        delete root;
    }
};

#endif // TREEMULTIMAP_INCLUDED
