//////////////////////////////////////////////////////////
// This class has been automatically generated on
// Thu Feb 26 20:45:07 2026 by ROOT version 6.36.08
// from TTree tree/OSCAR Tree
// found on file: test_tree.root
//////////////////////////////////////////////////////////

#ifndef tree_h
#define tree_h

#include <TChain.h>
#include <TFile.h>
#include <TROOT.h>
#include <TSelector.h>
#include <TTreeReader.h>
#include <TTreeReaderArray.h>
#include <TTreeReaderValue.h>

// Headers needed by this particular selector

class treeSelector : public TSelector
{
  public:
    TTreeReader fReader; //! the tree reader
    TTree *fChain = 0;   //! pointer to the analyzed TTree or TChain

    // Readers to access the data (delete the ones you do not need).
    TTreeReaderValue<Int_t> nb = {fReader, "nb"};
    TTreeReaderValue<Int_t> channe = {fReader, "nb"};
    TTreeReaderValue<UShort_t> channel = {fReader, "channelId.channel"};
    TTreeReaderArray<UShort_t> board = {fReader, "boardId.board"};

    treeSelector(TTree * /*tree*/ = 0)
    {
    }
    ~treeSelector() override
    {
    }
    Int_t Version() const override
    {
        return 2;
    }
    void Begin(TTree *tree) override;
    void SlaveBegin(TTree *tree) override;
    void Init(TTree *tree) override;
    bool Notify() override;
    bool Process(Long64_t entry) override;
    Int_t GetEntry(Long64_t entry, Int_t getall = 0) override
    {
        return fChain ? fChain->GetTree()->GetEntry(entry, getall) : 0;
    }
    void SetOption(const char *option) override
    {
        fOption = option;
    }
    void SetObject(TObject *obj) override
    {
        fObject = obj;
    }
    void SetInputList(TList *input) override
    {
        fInput = input;
    }
    TList *GetOutputList() const override
    {
        return fOutput;
    }
    void SlaveTerminate() override;
    void Terminate() override;

    ClassDefOverride(treeSelector, 0);
};

#endif

#ifdef tree_cxx
void treeSelector::Init(TTree *tree)
{
    // The Init() function is called when the selector needs to initialize
    // a new tree or chain. Typically here the reader is initialized.
    // It is normally not necessary to make changes to the generated
    // code, but the routine can be extended by the user if needed.
    // Init() will be called many times when running on PROOF
    // (once per file to be processed).

    fReader.SetTree(tree);
}

bool treeSelector::Notify()
{
    // The Notify() function is called when a new file is opened. This
    // can be either for a new TTree in a TChain or when when a new TTree
    // is started when using PROOF. It is normally not necessary to make changes
    // to the generated code, but the routine can be extended by the
    // user if needed. The return value is currently not used.

    return true;
}

#endif // #ifdef tree_cxx
