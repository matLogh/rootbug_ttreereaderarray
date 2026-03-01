#include <TChain.h>
#include <iostream>
#include <string>

#include "treeSelector.h"

void make_tree(std::string name)
{
    Int_t nb;
    UShort_t boardId[100];
    UShort_t channelId;

    TFile f(name.c_str(), "RECREATE");
    TTree *tree = new TTree("testtree", "test Tree");

    tree->Branch("nb", &nb, "nb/I");
    tree->Branch("channelId", channelId, "channel/s");
    tree->Branch("boardId", boardId, "board[nb]/s");

    // Fill tree with 10 entries
    for (Int_t i = 0; i < 10; i++)
    {
        nb = i + 1;
        channelId = i;
        for (Int_t j = 0; j < nb; j++)
        {
            boardId[j] = i;
        }

        tree->Fill();
    }
    tree->Write();
    f.Close();
}

int main(int argc, char *argv[])
{
    std::string fname{"test_tree.root"};
    make_tree(fname);

    TChain *chain = new TChain("testtree");

    chain->Add(fname.c_str());

    if (chain->GetEntries() == 0)
    {
        std::cerr << "Error: No entries found in chain" << std::endl;
        return 1;
    }

    treeSelector selector;
    chain->Process(&selector);

    return 0;
}
