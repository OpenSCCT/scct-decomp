// versus_mesh_striper_entry.cpp -- the function a program calls to turn a triangle list into strips

#include "versus_mesh_striper_constructed.h"

enum MeshPrimitiveType { MESH_TriangleList, MESH_TriangleStrip };

// One draw call: its primitive type and its vertex indices.
struct MeshPrimitiveGroup {
    MeshPrimitiveGroup() : Type(MESH_TriangleStrip), IndexCount(0), Indices(0) {}
    ~MeshPrimitiveGroup()
    {
        if (Indices)
            delete[] Indices;
        Indices = 0;
    }

    MeshPrimitiveType Type;
    unsigned int IndexCount;
    unsigned short *Indices;
};

extern int GMeshCacheSize;
extern bool GbMeshJoinStrips;
extern int GMeshMinStripLength;
extern bool GbMeshListsOnly;

// GenerateMeshStrips: strips, then one list of the faces that joined no strip.
void GenerateMeshStrips(const unsigned short *InIndices, unsigned int IndexCount,
                        MeshPrimitiveGroup **OutGroups, unsigned short *OutGroupCount)
{
    MeshIndexList Indices;
    Indices.resize(IndexCount);
    unsigned short MaxIndex = 0;
    unsigned int i;
    for (i = 0; i < IndexCount; i++) {
        Indices[i] = InIndices[i];
        if (InIndices[i] > MaxIndex)
            MaxIndex = InIndices[i];
    }

    MeshStripList Strips;
    MeshFaceList Faces;
    ConstructedMeshStriper Striper;
    Striper.Stripify(Indices, GMeshCacheSize, GMeshMinStripLength, MaxIndex, Strips, Faces);

    MeshVertexList Vertices;
    unsigned int StripCount = 0;
    if (GbMeshListsOnly) {
        *OutGroupCount = 1;
        *OutGroups = new MeshPrimitiveGroup[1];
        MeshPrimitiveGroup *Groups = *OutGroups;

        unsigned int ListCount = 0;
        for (i = 0; i < Strips.size(); i++)
            ListCount += Strips[i]->Faces.size() * 3;
        ListCount += Faces.size() * 3;

        Groups[0].Type = MESH_TriangleList;
        Groups[0].IndexCount = ListCount;
        Groups[0].Indices = new unsigned short[ListCount];

        unsigned int Index = 0;
        for (i = 0; i < Strips.size(); i++) {
            for (unsigned int j = 0; j < Strips[i]->Faces.size(); j++) {
                if (!MeshStriper::IsRepeated(Strips[i]->Faces[j])) {
                    Groups[0].Indices[Index++] = Strips[i]->Faces[j]->V0;
                    Groups[0].Indices[Index++] = Strips[i]->Faces[j]->V1;
                    Groups[0].Indices[Index++] = Strips[i]->Faces[j]->V2;
                } else {
                    Groups[0].IndexCount -= 3;
                }
            }
        }
        for (i = 0; i < Faces.size(); i++) {
            Groups[0].Indices[Index++] = Faces[i]->V0;
            Groups[0].Indices[Index++] = Faces[i]->V1;
            Groups[0].Indices[Index++] = Faces[i]->V2;
        }
    } else {
        Striper.CreateStrips(Strips, Vertices, GbMeshJoinStrips, StripCount);

        *OutGroupCount = StripCount;
        if (Faces.size() != 0)
            (*OutGroupCount)++;
        *OutGroups = new MeshPrimitiveGroup[*OutGroupCount];
        MeshPrimitiveGroup *Groups = *OutGroups;

        int Start = 0;
        for (unsigned int StripIndex = 0; StripIndex < StripCount; StripIndex++) {
            int Length;
            if (!GbMeshJoinStrips) {
                for (i = Start; i < Vertices.size(); i++) {
                    if (Vertices[i] == -1)
                        break;
                }
                Length = i - Start;
            } else {
                Length = Vertices.size();
            }

            Groups[StripIndex].Type = MESH_TriangleStrip;
            Groups[StripIndex].Indices = new unsigned short[Length];
            Groups[StripIndex].IndexCount = Length;
            int Index = 0;
            for (int j = Start; j < Start + Length; j++)
                Groups[StripIndex].Indices[Index++] = Vertices[j];
            Start += Length + 1;
        }

        if (Faces.size() != 0) {
            int List = *OutGroupCount - 1;
            Groups[List].Type = MESH_TriangleList;
            Groups[List].Indices = new unsigned short[Faces.size() * 3];
            Groups[List].IndexCount = Faces.size() * 3;
            int Index = 0;
            for (i = 0; i < Faces.size(); i++) {
                Groups[List].Indices[Index++] = Faces[i]->V0;
                Groups[List].Indices[Index++] = Faces[i]->V1;
                Groups[List].Indices[Index++] = Faces[i]->V2;
            }
        }
    }

    for (i = 0; i < Strips.size(); i++) {
        for (unsigned int j = 0; j < Strips[i]->Faces.size(); j++) {
            delete Strips[i]->Faces[j];
            Strips[i]->Faces[j] = 0;
        }
        delete Strips[i];
        Strips[i] = 0;
    }
    for (i = 0; i < Faces.size(); i++) {
        delete Faces[i];
        Faces[i] = 0;
    }
}
