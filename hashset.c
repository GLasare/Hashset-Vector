#include "hashset.h"
#include <assert.h>
#include <stdlib.h>
#include <string.h>
#include <stdio.h>

void HashSetNew(hashset *h, int elemSize, int numBuckets,
		HashSetHashFunction hashfn, HashSetCompareFunction comparefn, HashSetFreeFunction freefn){
	assert(elemSize > 0 && numBuckets > 0 && hashfn != NULL && comparefn != NULL);
	h->elemsize = elemSize;
	h->numbuckets = numBuckets;
	h->numelems = 0;
	h->hashfn = hashfn;
	h->comparefn = comparefn;
	h->freefn = freefn;

	h->base = malloc(numBuckets*sizeof(vector*));
	for(int i =0; i < numBuckets; i++){
		vector* curelem = malloc(sizeof(vector));
		VectorNew(curelem,elemSize,freefn,0);
		*(h->base+i) = curelem;
	}

	assert(h->base != NULL);
}

void HashSetDispose(hashset *h){
		for(int i =0; i < h->numbuckets; i++){
			vector* curelem = *(h->base+i);
			VectorDispose(curelem);
			free(curelem);
		}
	free(h->base);
}

int HashSetCount(const hashset *h)
{ return h->numelems; }

void HashSetMap(hashset *h, HashSetMapFunction mapfn, void *auxData){
	assert(mapfn != NULL);
	 for(int i =0; i < h->numbuckets; i++){
	 	vector* curelem = *(h->base+i);
	 	VectorMap((vector*)curelem,mapfn,auxData);
	 }
}

void HashSetEnter(hashset *h, const void *elemAddr){
	assert(elemAddr != NULL);
	int curNumBucket = h->hashfn(elemAddr,h->numbuckets);
	assert(curNumBucket >= 0 && curNumBucket < h->numbuckets);

	vector* curelem = *(h->base+curNumBucket);	  
	int res = VectorSearch(curelem,elemAddr,h->comparefn,0,true);
	if(res == -1) {
		VectorAppend(curelem,elemAddr);
		VectorSort(curelem,h->comparefn);
		h->numelems++;
	} else {
		VectorReplace(curelem,elemAddr,res);
	}
    
}

void *HashSetLookup(const hashset *h, const void *elemAddr){
	assert(elemAddr != NULL);
	int curNumBucket = h->hashfn(elemAddr,h->numbuckets);
	assert(curNumBucket >= 0 && curNumBucket < h->numbuckets);

	vector* curelem = *(h->base+curNumBucket);		  
	int res = VectorSearch(curelem,elemAddr,h->comparefn,0,true);

	if(res == -1) return NULL;
	return VectorNth((vector*)curelem,res);
}
