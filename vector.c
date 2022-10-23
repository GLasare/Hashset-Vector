#include "vector.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>

void VectorNew(vector *v, int elemSize, VectorFreeFunction freeFn, int initialAllocation) {
    v->logLen = 0;
    v->elemsize = elemSize;
    v->allocLen = initialAllocation;

    v->freefn = freeFn;
    assert(elemSize > 0 && initialAllocation >= 0);
    v->base = malloc(elemSize * initialAllocation);
    assert(v->base != NULL);
}

void VectorDispose(vector *v){
    assert(v->base != NULL);

    if(v->freefn != NULL) {
         for(int i = 0; i < v->logLen; i++){
            void* elem = (char*)v->base + i*v->elemsize;
            v->freefn(elem);
         } 
     }
    free(v->base);
}

int VectorLength(const vector *v){
     return v->logLen; 
}

void *VectorNth(const vector *v, int position){
    assert(position < v->logLen && position >= 0);
    void* base = (char*)v->base + v->elemsize*position;
    return base; 
}

void VectorReplace(vector *v, const void *elemAddr, int position){
    assert(position >= 0 && position < v->logLen);
    void * elem = VectorNth(v,position);  
    if(v->freefn != NULL) v->freefn(elem);  
    memcpy(elem,elemAddr,v->elemsize);
}

void VectorInsert(vector *v, const void *elemAddr, int position){
    assert(position >= 0 && position <= v->logLen);
    if(v->logLen == v->allocLen){
        if(v->allocLen == 0) v->allocLen++;
        v->allocLen *= 2;
        v->base = realloc(v->base,v->allocLen*v->elemsize);
    }

    if(position == v->logLen){
        VectorAppend(v,elemAddr);
        return;
    }

    void * curelem = VectorNth(v,position);
    int tmpMem = (v->logLen-position)*v->elemsize;

    memmove((char*)curelem + v->elemsize,curelem,tmpMem);    
    memcpy(curelem,elemAddr,v->elemsize);
    v->logLen++;
}

void VectorAppend(vector *v, const void *elemAddr){
    if(v->logLen == v->allocLen){
        if(v->allocLen == 0) v->allocLen++;
        v->allocLen *= 2;
        v->base = realloc(v->base,v->allocLen*v->elemsize);
    }
    void * base = v->base;
    base = (char*)base + v->logLen*v->elemsize;
    memcpy(base,elemAddr,v->elemsize);    
    v->logLen++;
}

void VectorDelete(vector *v, int position){
    assert(position>=0 && position < v->logLen);
    void* curelem = VectorNth(v,position);
    if(v->freefn != NULL) v->freefn(curelem);
    memmove(curelem,(char*)curelem + v->elemsize,v->elemsize*(v->logLen-position-1));
    v->logLen--;
}

void VectorSort(vector *v, VectorCompareFunction compare){
    assert(compare != NULL);
    qsort(v->base,v->logLen,v->elemsize,compare);
}

void VectorMap(vector *v, VectorMapFunction mapFn, void *auxData){
    assert(mapFn != NULL);
    void* base = v->base;
    for(int i =0; i < v->logLen; i++){
        void * elem = (char*)base + i*v->elemsize;
        mapFn(elem,auxData);
    }
}

static const int kNotFound = -1;
int VectorSearch(const vector *v, const void *key, VectorCompareFunction searchFn, int startIndex, bool isSorted){
    assert(searchFn != NULL && key != NULL);
    assert(startIndex >= 0 && startIndex <= v->logLen); 
    if(isSorted){
        void* keyelem = bsearch(key,(char*)v->base + startIndex*v->elemsize,v->logLen-startIndex,v->elemsize,searchFn);
        if(keyelem == NULL) return kNotFound;
        return ((char*)keyelem - (char*)v->base)/v->elemsize;
    }

        for(int i =0; i < v->logLen-startIndex; i++){
            void* curelem = (char*)v->base + (startIndex+i)*v->elemsize;
            if(searchFn(curelem,key) == 0) return startIndex + i;
        }

    return kNotFound;
} 
