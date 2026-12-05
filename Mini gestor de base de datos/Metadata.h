#ifndef METADATA_H
#define METADATA_H

using namespace std;

struct Metadata {
    int frameID;
    int pageID;
    bool dirtyBit;
    int pinCount;

    Metadata(int id = 0) {
        frameID = id;
        pageID = -1;
        dirtyBit = false;
        pinCount = 0;
    }
};

#endif
