// versus_mesh_striper_search.cpp -- finds the strips of the mesh striper by trial

#include "versus_mesh_striper.h"

// The object that owns the set defines the tree's shared empty node.
extern template class std::_Tree<MeshFace *, MeshFace *, std::set<MeshFace *>::_Kfn,
                                 std::less<MeshFace *>, std::allocator<MeshFace *> >;

// MeshStriper::FindAllStrips
void MeshStriper::FindAllStrips(MeshStripList &Strips, MeshFaceList &Faces, MeshEdgeList &Edges,
                                int SampleCount)
{
    int NextStripId = 0;
    int NextTrialId = 0;
    bool bDone = false;

    while (!bDone) {
        MeshStripList *Trials = new MeshStripList[SampleCount * 6];
        int NextTrial = 0;
        std::set<MeshFace *> StartFaces;

        int i;
        for (i = 0; i < SampleCount; i++) {
            MeshFace *Face = FindStartFace(Faces, Edges);
            if (!Face) {
                bDone = true;
                break;
            }
            if (StartFaces.find(Face) != StartFaces.end())
                continue;
            StartFaces.insert(Face);

            MeshEdge *Edge01 = FindEdge(Edges, Face->V0, Face->V1);
            MeshStrip *Strip01 = new MeshStrip(MeshStripStart(Face, Edge01, true),
                                              NextStripId++, NextTrialId++);
            Trials[NextTrial++].push_back(Strip01);

            MeshEdge *Edge10 = FindEdge(Edges, Face->V0, Face->V1);
            MeshStrip *Strip10 = new MeshStrip(MeshStripStart(Face, Edge10, false),
                                              NextStripId++, NextTrialId++);
            Trials[NextTrial++].push_back(Strip10);

            MeshEdge *Edge12 = FindEdge(Edges, Face->V1, Face->V2);
            MeshStrip *Strip12 = new MeshStrip(MeshStripStart(Face, Edge12, true),
                                              NextStripId++, NextTrialId++);
            Trials[NextTrial++].push_back(Strip12);

            MeshEdge *Edge21 = FindEdge(Edges, Face->V1, Face->V2);
            MeshStrip *Strip21 = new MeshStrip(MeshStripStart(Face, Edge21, false),
                                              NextStripId++, NextTrialId++);
            Trials[NextTrial++].push_back(Strip21);

            MeshEdge *Edge20 = FindEdge(Edges, Face->V2, Face->V0);
            MeshStrip *Strip20 = new MeshStrip(MeshStripStart(Face, Edge20, true),
                                              NextStripId++, NextTrialId++);
            Trials[NextTrial++].push_back(Strip20);

            MeshEdge *Edge02 = FindEdge(Edges, Face->V2, Face->V0);
            MeshStrip *Strip02 = new MeshStrip(MeshStripStart(Face, Edge02, false),
                                              NextStripId++, NextTrialId++);
            Trials[NextTrial++].push_back(Strip02);
        }

        int TrialCount = NextTrial;
        for (i = 0; i < TrialCount; i++) {
            Trials[i][0]->Build(Edges, Faces);
            MeshStripStart Start(0, 0, false);
            int TrialId = Trials[i][0]->TrialId;
            MeshStrip *Strip = Trials[i][0];
            while (FindTraversal(Faces, Edges, Strip, Start)) {
                Strip = new MeshStrip(Start, NextStripId++, TrialId);
                Strip->Build(Edges, Faces);
                Trials[i].push_back(Strip);
            }
        }

        int BestTrial = 0;
        double BestValue = 0.0;
        for (i = 0; i < TrialCount; i++) {
            const float LengthWeight = 1.0f;
            const float CountWeight = 0.0f;
            float Length = GetAverageLength(Trials[i]);
            float Count = (float)Trials[i].size();
            float Value = Length * LengthWeight + Count * CountWeight;
            if (Value > BestValue) {
                BestValue = Value;
                BestTrial = i;
            }
        }

        CommitStrips(Strips, Trials[BestTrial]);

        for (i = 0; i < TrialCount; i++) {
            if (i == BestTrial)
                continue;
            int StripCount = Trials[i].size();
            for (int j = 0; j < StripCount; j++) {
                MeshStrip *Strip = Trials[i][j];
                delete Strip;
            }
        }

        delete[] Trials;
    }
}
