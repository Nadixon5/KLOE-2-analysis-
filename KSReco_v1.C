#include "PlotStyle.C"
#include <iostream>
#include <cmath>
#include "TSystem.h"
#include "TChain.h"
#include "TFile.h"
#include "TH1F.h"
#include "TVector3.h"
#include "TLorentzVector.h"

using namespace std;

void KSReco_v1(const char *output="KS_Reconstructed.root")
{
    gSystem->Load("libPhysics");
    gStyle->SetOptStat(0);

    TRandom3 rand(0);
    TRandom3 smearRand(0);

    // Stałe
    const double M_PI0 = 134.9768;   // MeV
    const double c = 29.9792458;   // cm/ns  

    // Wagi (tak musi być!)
    const double wMC = 1.0 * 400;
    const double wData = 1.0 * 400;

    const double accidentalProbability = 0.439;

    // POWRÓT DO STARYCH WARTOŚCI

    const double pionMass1SigmaMC = 21.1367;
    const double pionMass2SigmaMC = 21.0655;
    const double pionMass1SigmaData = 22.2932;
    const double pionMass2SigmaData = 21.9706;

    const double sigmaEKS_MC = 46.0933; // zmiana o +1!
    const double sigmaPxKS_MC = 26.182;
    const double sigmaPyKS_MC = 28.415;
    const double sigmaPzKS_MC = 25.121;
    
    const double sigmaEKS_Data = 49.4114; //zmiana o -1!
    const double sigmaPxKS_Data = 28.209;
    const double sigmaPyKS_Data = 30.585;
    const double sigmaPzKS_Data = 26.499;

    const double pionAngleSigmaMC = 3.46682;
    const double pionAngleSigmaData = 3.64829;

    // Rozmycia !?
    const double smearDeltaE = sqrt(pow(50.1048,2) - pow(49.7146,2));
    const double smearDeltaPx = sqrt(pow(28.9229,2) - pow(28.1326,2)); // OK 
    const double smearDeltaPy = sqrt(pow(31.587,2) - pow(30.512,2));
    const double smearDeltaPz = sqrt(pow(26.9495,2) - pow(26.4099,2));
    const double smearMass1   = sqrt(pow(23.1833,2) - pow(22.4307,2)); // OK
    const double smearMass2   = sqrt(pow(22.7756,2) - pow(22.0449,2)); // OK
    const double smearPionAngle = sqrt(pow(3.816,2) - pow(3.6527,2));

    // tak musi być, żebym nie połączyła wszystkie pliki w jeden histogram!
    TChain mc("KS_3PI0/h1");
    mc.Add("/home/nadusia/Documents/KLOE-2_analysis/mc/*.root");

    TChain data("KS_3PI0/h1");
    data.Add("/home/nadusia/Documents/KLOE-2_analysis/data/*.root");

    // Zmienne
    Float_t coord[10][5];
    Float_t energ[10];
    Float_t Vp[3];
    Float_t pshortcr[4];
    Float_t beta;
    Float_t poso[5];
    Char_t npronti;
    Int_t vetocos;
    Int_t Crflag;
    UInt_t phiwordmc;
    UInt_t Kswordmc;
    UInt_t Klwordmc;
    UInt_t filfowd;
    UShort_t Ecltag;
    UChar_t nsel[4];
    Int_t phidec;
    Float_t lxy;
    Int_t pnum1[100];
    Int_t speng[10];

    // raz dla mc tła i raz dla danych
    mc.SetBranchAddress("coord",coord);
    mc.SetBranchAddress("energ",energ);
    mc.SetBranchAddress("Vp",Vp);
    mc.SetBranchAddress("pshortcr",pshortcr);
    mc.SetBranchAddress("npronti",&npronti);
    mc.SetBranchAddress("vetocos",&vetocos);
    mc.SetBranchAddress("Crflag",&Crflag);
    mc.SetBranchAddress("beta",&beta);
    mc.SetBranchAddress("poso",poso);
    mc.SetBranchAddress("filfowd", &filfowd);
    mc.SetBranchAddress("phiwordmc",&phiwordmc);
    mc.SetBranchAddress("Kswordmc",&Kswordmc);
    mc.SetBranchAddress("Ecltag", &Ecltag);
    mc.SetBranchAddress("nsel", nsel);
    mc.SetBranchAddress("Klwordmc", &Klwordmc);
    mc.SetBranchAddress("phidec", &phidec);
    mc.SetBranchAddress("lxy", &lxy);
    mc.SetBranchAddress("pnum1", pnum1);
    mc.SetBranchAddress("speng", speng);

    data.SetBranchAddress("beta",&beta);
    data.SetBranchAddress("poso",poso);
    data.SetBranchAddress("coord",coord);
    data.SetBranchAddress("energ",energ);
    data.SetBranchAddress("Vp",Vp);
    data.SetBranchAddress("pshortcr",pshortcr);
    data.SetBranchAddress("npronti",&npronti);
    data.SetBranchAddress("vetocos",&vetocos);
    data.SetBranchAddress("Crflag",&Crflag);
    data.SetBranchAddress("filfowd", &filfowd);
    data.SetBranchAddress("Ecltag", &Ecltag);
    data.SetBranchAddress("nsel", nsel);

    // Histogramy
    // TH1F("nazwa", "tytuł", liczba_binów, minimum_X, maksimum_X)

    TH1F *hMassMC =
    new TH1F("hMassMC","K_{S} mass;M_{4#gamma} [MeV/c^{2}];Events",250,200,700);

    TH1F *hMassData =
    new TH1F("hMassData","K_{S} from 4#gamma;M_{K_{S}} [MeV/c^{2}];Events",250,200,700);

    TH1F *hDeltaPxMC =
    new TH1F("hDeltaPxMC","Delta P_{x};#Delta P_{x} [MeV/c];Events",200,-300,300);

    TH1F *hDeltaPyMC =
    new TH1F("hDeltaPyMC","Delta P_{y};#Delta P_{y} [MeV/c];Events",200,-300,300);

    TH1F *hDeltaPzMC =
    new TH1F("hDeltaPzMC","Delta P_{z};#Delta P_{z} [MeV/c];Events",200,-300,300);

    TH1F *hDeltaPxData =
    new TH1F("hDeltaPxData","Delta P_{x};#Delta P_{x} [MeV/c];Events",200,-300,300);

    TH1F *hDeltaPyData =
    new TH1F("hDeltaPyData","Delta P_{y};#Delta P_{y} [MeV/c];Events",200,-300,300);

    TH1F *hDeltaPzData =
    new TH1F("hDeltaPzData","Delta P_{z};#Delta P_{z} [MeV/c];Events",200,-300,300);

    TH1F *hNprontiMC =
    new TH1F("hNprontiMC","Number of prompt photons;N_{prompt};Events",11,-0.5,10.5);

    TH1F *hNprontiData =
    new TH1F("hNprontiData","Number of prompt photons;N_{prompt};Events",11,-0.5,10.5);

    TH1F *hBetaMC =
    new TH1F("hBetaMC","#beta;#beta;Events",120,0.18,0.30);

    TH1F *hBetaData =
    new TH1F("hBetaData","#beta;#beta;Events",120,0.18,0.30);

    TH1F *hPosoEnergyMC =
    new TH1F("hPosoEnergyMC","KL crash energy;E_{KL crash} [MeV];Events",100,0,800);

    TH1F *hPosoEnergyData =
    new TH1F("hPosoEnergyData","KL crash energy;E_{KL crash} [MeV];Events",100,0,800);
    
    TH1F *hRminMC = 
    new TH1F("hRminMC", "R_{min};R_{min} [cm];Events",250,0,400);

    TH1F *hRminData = 
    new TH1F("hRminData", "R_{min};R_{min} [cm];Events",250,0,400);

    TH1F *hDeltaTMaxMC =
    new TH1F("hDeltaTMaxMC","Max time difference;#Delta t_{max} [ns];Events",200, -2, 4);

    TH1F *hDeltaTMaxData =
    new TH1F("hDeltaTMaxData","Max time difference;#Delta t_{max} [ns];Events",200, -2, 4);

    TH1F *hDeltaTMC =
    new TH1F("hDeltaTMC","Time differences between clusters;#Delta t [ns];Events",200, -4, 4);

    TH1F *hDeltaTData =
    new TH1F("hDeltaTData","Time differences between clusters;#Delta t [ns];Events",200, -4, 4);

    TH1F *hTGammaMC =
    new TH1F("hTGammaMC","t_{#gamma} = t - R/c; t_{#gamma} [ns];Events",250, -4, 4);

    TH1F *hTGammaData =
    new TH1F("hTGammaData","t_{#gamma} = t - R/c; t_{#gamma} [ns];Events",250, -4, 4);

    TH1F *hChi2_2piMC =
    new TH1F("hChi2_2piMC","#chi^{2}_{2#pi};#chi^{2}_{2#pi};Events",200, -50, 140);
    
    TH1F *hChi2_2piData =
    new TH1F("hChi2_2piData","#chi^{2}_{2#pi};#chi^{2}_{2#pi};Events",200, -50, 140);

    TH1F *hPionAngleMC =
    new TH1F("hPionAngleMC","Angle between #pi^{0} and #pi^{0};#angle(#pi^{0},#pi^{0}) [deg];Events",180, 0, 260);

    TH1F *hPionAngleData =
    new TH1F("hPionAngleData","Angle between #pi^{0} and #pi^{0};#angle(#pi^{0},#pi^{0}) [deg];Events",180, 0, 260);

    TH1F *hPionMass1MC =
    new TH1F("hPionMass1MC", "First #pi^{0} mass;M_{#gamma#gamma} [MeV/c^{2}];Events",180, 0, 300);

    TH1F *hPionMass2MC =
    new TH1F("hPionMass2MC", "Second #pi^{0} mass;M_{#gamma#gamma} [MeV/c^{2}];Events",180, 0, 300);

    TH1F *hPionMass1Data =
    new TH1F("hPionMass1Data","First #pi^{0} mass;M_{#gamma#gamma} [MeV/c^{2}];Events",180, 0, 300);

    TH1F *hPionMass2Data =
    new TH1F("hPionMass2Data","Second #pi^{0} mass;M_{#gamma#gamma} [MeV/c^{2}];Events",180, 0, 300);

    TH1F *hDeltaEMC =
    new TH1F("hDeltaEMC","#Delta E_{K_{S}};E_{K_{S}}^{crash}-E_{K_{S}}^{4#gamma} [MeV];Events",200,-300,300);

    TH1F *hDeltaEData =
    new TH1F("hDeltaEData","#Delta E_{K_{S}};E_{K_{S}}^{crash}-E_{K_{S}}^{4#gamma} [MeV];Events",200,-300,300);

    TH2D *hBetaVsEcrashMC = 
    new TH2D("hBetaVsEcrashMC","MC;#beta;E_{KL crash} [MeV]",100, 0.18, 0.28,100, 100, 800);

    TH2D *hBetaVsEcrashData = 
    new TH2D("hBetaVsEcrashData","Data;#beta;E_{KL crash} [MeV]",100, 0.18, 0.28,100, 100, 800);

    TH1F *hEKS4GammaMC =
    new TH1F("hEKS4GammaMC","K_{S} energy from 4#gamma;E_{K_{S}}^{4#gamma} [MeV];Events",120,200,800);

    TH1F *hEKS4GammaData =
    new TH1F("hEKS4GammaData","K_{S} energy from 4#gamma;E_{K_{S}}^{4#gamma} [MeV];Events",120,200,800);

    TH1F *hDeltaENormMC = new TH1F("hDeltaENormMC",
    "Normalized #Delta E_{K_{S}};#Delta E_{K_{S}}/#sigma_{#Delta E_{K_{S}}};Events",120,-5,5);

    TH1F *hDeltaENormData = new TH1F("hDeltaENormData",
    "Normalized #Delta E_{K_{S}};#Delta E_{K_{S}}/#sigma_{#Delta E_{K_{S}}};Events",120,-5,5);

    //  Counters
    // Long64_t nAllEventsMC   = 0;
    // Long64_t nAftervetocosMC = 0;
    // Long64_t nAfterCrflagMC = 0;
    // Long64_t nAfterBetaMC    = 0;
    // Long64_t nAfterCorrKLCrashEnergyMC = 0;
    // Long64_t nAfterFilfowdMC = 0;
    // Long64_t nAfterECLMC = 0; 
    // Long64_t nAfterTrackVetoMC = 0; 
    
    Long64_t accidentalCount[11][11] = {};
    // Long64_t nAfterPhiwordmcRozne = 0;
    // Long64_t nAfterPhiwordmcRowne = 0;
    // Long64_t nAfterKswordmcRozne = 0;
    // Long64_t nAfterKswordmcRowne = 0;

    // Long64_t nAllEventsData   = 0;
    // Long64_t nAftervetocosData = 0;
    // Long64_t nAfterCrflagData = 0;
    // Long64_t nAfterNprontiData  = 0;
    // Long64_t nAfterBetaData    = 0;
    // Long64_t nCutData = 0;
    // Long64_t nAfterFilfowdData = 0;
    // Long64_t nAfterECLData = 0; 
    // Long64_t nAfterTrackVetoData = 0; 

    double nBefore = 0.0;
    double nAfter = 0.0;
    double nBefore_0_5 = 0.0;
    double nBefore_6_10 = 0.0;
    double nAfter_0_5 = 0.0;
    double nAfter_6_10 = 0.0;

    //-------------------------------------------------------//
    // -------------------Event loop dla mc------------------//
    //-------------------------------------------------------//

    Long64_t Nmc = mc.GetEntries();
    for(Long64_t iev=0; iev<Nmc; iev++)
    {

        mc.GetEntry(iev);

        // hNprontiMC->Fill(npronti,wMC);
        // nAllEventsMC++;

        //-----------! WARUNKI !-----------//

        //---NPRONTI---//
        // if(npronti!=4) continue;
        if(npronti > 10) continue;

        //---ECLTAG---//
        if(Ecltag == 0) continue;
        // nAfterECLMC++;

        //---FILFOWD---//
        if ((filfowd & (1 << 20)) == 0) continue;
        // nAfterFilfowdMC++;

        //---CRFLAG---//
        if(Crflag<=0) continue;
        // nAfterCrflagMC++;

        //---VETOCOS---//
        if(vetocos>0) continue;
        // nAftervetocosMC++;

        //---NEW ENERGY CUT---///
        double Ecrash = poso[4];
        if(Ecrash > 650) continue;

        //---TRACK VETO---//
        if(nsel[0] > 0) continue;

        //---KSWORDMC---//

        // if (Kswordmc == 1799) continue;
        // nAfterKswordmcRozne++;
        // if (Kswordmc != 1799) continue;
        // nAfterKswordmcRowne++;   

        //---PHIWORDMC---//

        // if (phiwordmc == 1034) continue;
        // nAfterPhiwordmcRozne++;
        // if (phiwordmc != 1034) continue;
        // nAfterPhiwordmcRowne++;

        //--- CUT NA SKORYGOWANĄ ENERGIĘ ---//
        // if (poso[4] < 150.) continue;
        //nAfterCorrKLCrashEnergyMC++;

        //---BETA---//
        // if(beta < 0.2 || beta > 0.225) continue;
        //nAfterBetaMC++;
        
        double efficiencyWeight = (npronti <= 5) ? 400.0 : 1.0;

        nBefore += efficiencyWeight;

        if(npronti <= 5)
            nBefore_0_5 += efficiencyWeight;
        else
            nBefore_6_10 += efficiencyWeight;


        //--- ACCIDENTAL CORRECTION ---//

        int nAccidental = 0;

        int survivingPrompt[10];
        int nSurviving = 0;

        for(int j = 0; j < npronti; j++)
        {
            int cluster = speng[j];

            if(pnum1[cluster] == 0)
            {
                if(rand.Rndm() < accidentalProbability)
                {
                    nAccidental++;
                    continue;
                }
            }

            // Foton przetrwał korekcję
            survivingPrompt[nSurviving++] = j;
        }

        accidentalCount[(int)npronti][nAccidental]++;

        int nprontiCorrected = nSurviving;

        hNprontiMC->Fill(nprontiCorrected, wMC);

        if(nprontiCorrected != 4) continue;

        nAfter += efficiencyWeight;

        if(npronti <= 5)
            nAfter_0_5 += efficiencyWeight;
        else
            nAfter_6_10 += efficiencyWeight;


        //---BETA SMEARING---//
        double betaSmeared = beta * (1.0 + 0.01395* gRandom->Gaus(0.0, 1.0)) + 0.0002;

        // ---KOREKCJA SKALI ENERGII---//
        for(int i=0; i<4; i++) {

            int idx = survivingPrompt[i];

            int j = (int)(energ[idx] / 10.0);

            double Rxy = sqrt(
                coord[idx][0]*coord[idx][0] +
                coord[idx][1]*coord[idx][1]
            );

            if(Rxy >= 200.0) {

                energ[idx] *= (1.053 - 0.001*j);

            } else {

                energ[idx] *= (1.050 - 0.001*j);
            }
        }

        //--- KOREKCJA ENERGII KL CRASH ---//

        double lxy    = sqrt(poso[0]*poso[0] + poso[1]*poso[1]);

        // Czy event jest FAKE?
        bool fake =
            (nsel[0] > 0 && Klwordmc != 0 && Klwordmc != 10)
            || phidec != 2
            || Kswordmc == 2312;

        if (!fake)
        {
            // TRUE KL-CRASH
            if (lxy > 200 && lxy < 226)
            {
                int iCrash = (int)(Ecrash - 100.0);

                Ecrash *= (1.06 + iCrash * 0.0001);
            }
            // else: energia pozostaje bez zmian
        }

        poso[4] = Ecrash;
        
        //-----------------------//
        //    KS from 4 gamma    //
        //-----------------------//

        TLorentzVector KS(0.,0.,0.,0.);
        TLorentzVector gamma[4];

        for(int i=0;i<4;i++)
        {
            int idx = survivingPrompt[i];

            double x = coord[idx][0];
            double y = coord[idx][1];
            double z = coord[idx][2];
            double E = energ[idx];

            TVector3 r(
                x - Vp[0],
                y - Vp[1],
                z - Vp[2]);

            TVector3 dir = r.Unit();

            gamma[i].SetPxPyPzE(
                E*dir.X(),
                E*dir.Y(),
                E*dir.Z(),
                E);

            KS += gamma[i];
        }

        // ----------------------//
        //    KS from KL crash   //
        // ----------------------//

        TLorentzVector KScr;

        KScr.SetPxPyPzE(
            pshortcr[0],
            pshortcr[1],
            pshortcr[2],
            pshortcr[3]
        );

        double deltaE = KScr.E() - KS.E();
        double deltaPx = KScr.Px() - KS.Px();
        double deltaPy = KScr.Py() - KS.Py();
        double deltaPz = KScr.Pz() - KS.Pz();

        hDeltaEMC->Fill(deltaE + smearRand.Gaus(0.0, smearDeltaE), wMC);
        hDeltaENormMC->Fill(deltaE / sigmaEKS_MC,wMC); // + smearRand.Gaus(0.0, smearDeltaE))
        hDeltaPxMC->Fill(deltaPx + smearRand.Gaus(0.0, smearDeltaPx), wMC);
        hDeltaPyMC->Fill(deltaPy + smearRand.Gaus(0.0, smearDeltaPy), wMC);
        hDeltaPzMC->Fill(deltaPz + smearRand.Gaus(0.0, smearDeltaPz), wMC);

        // ------------------------------------------------------------
        // BOOST TO KS REST FRAME
        //
        // KScr = KS four-momentum determined from KL crash.
        // We boost all photons by -beta(KS).
        // ------------------------------------------------------------

        TVector3 betaKS = KScr.BoostVector();

        TLorentzVector gammaKSframe[4];

        for(int i = 0; i < 4; i++)
        {
            gammaKSframe[i] = gamma[i];

            // transformation to KS rest frame
            gammaKSframe[i].Boost(-betaKS);
        }

        int pairs[3][4] = {
            {0,1,2,3},
            {0,2,1,3},
            {0,3,1,2}
        };

        double bestChi2 = 1e30;
        int bestCombination = -1;

        double bestMass1 = -1.;
        double bestMass2 = -1.;
        double bestAngle = -1.;

        // LOOP OVER 3 POSSIBLE pi0-pi0 COMBINATIONS
        for(int c = 0; c < 3; c++)
        {
            int i1 = pairs[c][0];
            int i2 = pairs[c][1];
            int i3 = pairs[c][2];
            int i4 = pairs[c][3];

            // pi0 four-momenta
            TLorentzVector pion1 = gammaKSframe[i1] + gammaKSframe[i2];
            TLorentzVector pion2 = gammaKSframe[i3] + gammaKSframe[i4];

            // reconstructed pi0 masses
            double m1 = pion1.M();
            double m2 = pion2.M();

            // angle between pi0 momenta in KS rest frame
            double angle = pion1.Vect().Angle(pion2.Vect()) * 180.0 / TMath::Pi();

            // --------------------------------------------------------
            // CHI2
            // --------------------------------------------------------

            double chi2Mass1 = pow((m1 - M_PI0)/ pionMass1SigmaMC,2);
            double chi2Mass2 = pow((m2 - M_PI0)/ pionMass2SigmaMC,2);

            double chi2Angle = pow((angle - 180.0)/ pionAngleSigmaMC,2);

            double sumGammaE = 0.0;
            double sumGammaPx = 0.0;
            double sumGammaPy = 0.0;
            double sumGammaPz = 0.0;

            for(int i = 0; i < 4; i++)
            {
                sumGammaE  += gamma[i].E();
                sumGammaPx += gamma[i].Px();
                sumGammaPy += gamma[i].Py();
                sumGammaPz += gamma[i].Pz();
            }

            double deltaE = KScr.E() - sumGammaE;
            double chi2Energy = pow(deltaE / sigmaEKS_MC,2);

            double deltaPx = KScr.Px() - sumGammaPx;
            double chi2Px = pow(deltaPx / sigmaPxKS_MC,2);

            double deltaPy = KScr.Py() - sumGammaPy;
            double chi2Py = pow(deltaPy / sigmaPyKS_MC,2);

            double deltaPz = KScr.Pz() - sumGammaPz;
            double chi2Pz = pow(deltaPz / sigmaPzKS_MC,2);


            double chi2 = chi2Mass1 + chi2Mass2 + chi2Angle + chi2Energy                    
                         + chi2Px + chi2Py + chi2Pz;

            // choose the best combination

            if(chi2 < bestChi2)
            {
                bestChi2 = chi2;
                bestCombination = c;

                bestMass1 = m1;
                bestMass2 = m2;
                bestAngle = angle;
            }
        }

        // SAVE BEST COMBINATION

        if(bestCombination >= 0)
        {
            hPionMass1MC->Fill(bestMass1 + smearRand.Gaus(0.0, smearMass1), wMC);
            hPionMass2MC->Fill(bestMass2 + smearRand.Gaus(0.0, smearMass2), wMC);
            hPionAngleMC->Fill(bestAngle + smearRand.Gaus(0.0, smearPionAngle), wMC);;

            hChi2_2piMC->Fill(bestChi2, wMC);
        }

        
        // Fill histograms
        hMassMC->Fill(KS.M(),wMC);
        hEKS4GammaMC->Fill(KS.E(),wMC);
        hBetaMC->Fill(betaSmeared,wMC);
        // hBetaMC->Fill(beta,wMC);
        hPosoEnergyMC->Fill(poso[4],wMC);
        hBetaVsEcrashMC->Fill(betaSmeared, poso[4], wMC);
        // hBetaVsEcrashMC->Fill(beta, poso[4], wMC);

        double tGamma[10];

        // coord[i][3] = R [cm]
        // coord[i][4] = t [ns]
        // t_gamma = t - R/c

        for(int i = 0; i < 4; i++)
{
            int idx = survivingPrompt[i];

            double R = coord[idx][3];
            double t = coord[idx][4];

            tGamma[i] = t - R/c;

            hTGammaMC->Fill(tGamma[i],wMC);
        }

        // WSZYSTKIE RÓŻNICE CZASOWE MIĘDZY KLASTRAMI

        double maxDeltaT = 0.0;

        for(int i = 0; i < 4; i++) {

            for(int j = i+1; j < 4; j++) {

                double deltaT = tGamma[i] - tGamma[j];

                hDeltaTMC->Fill(deltaT,wMC);

                double absDeltaT = fabs(deltaT);

                if(absDeltaT > maxDeltaT)
                    maxDeltaT = absDeltaT;
            }
        }

        hDeltaTMaxMC->Fill(maxDeltaT,wMC);

        double Rmin = 1e9;

        for(int i = 0; i < 4; i++) {

            int idx1 = survivingPrompt[i];

            for(int j = i + 1; j < 4; j++) {

                int idx2 = survivingPrompt[j];

                double dx = coord[idx1][0] - coord[idx2][0];
                double dy = coord[idx1][1] - coord[idx2][1];
                double dz = coord[idx1][2] - coord[idx2][2];

                double distance = sqrt(dx*dx + dy*dy + dz*dz);

                if(distance < Rmin)
                    Rmin = distance;
            }
        }

        hRminMC->Fill(Rmin,wMC);

    }

    //-------------------------------------------------------//
    // -----------------Event loop dla data------------------//
    //-------------------------------------------------------//

    Long64_t Ndata = data.GetEntries();
    for(Long64_t iev=0; iev<Ndata; iev++)
    {

        data.GetEntry(iev);

        // hNprontiData->Fill(npronti,wData);
        // nAllEventsData++;

        //---TRACK VETO---//
        if(nsel[0] > 0) continue;

        //---ECLTAG---//
        if(Ecltag == 0) continue;
        // nAfterECLData++;

        //---FILFOWD---//
        if ((filfowd & (1 << 20)) == 0) continue;
        // nAfterFilfowdData++;

        //---CRFLAG---//
        if(Crflag<=0) continue;
        // nAfterCrflagData++;

        //---VETOCOS---//
        if(vetocos>0) continue;
        // nAftervetocosData++;

        //---NPRONTI---//
        if(npronti!=4) continue;
        // nAfterNprontiData++;

        //---NEW ENERGY CUT---///
        double Ecrash = poso[4];
        if(Ecrash > 650) continue;

        // if (poso[4] < 150.) continue;
        //nCutData++;

        // if(beta < 0.2 || beta > 0.225) continue;
        //nAfterBetaData++;

        //-------------------------
        //    KS from 4 gamma    //
        //-------------------------

        TLorentzVector KS(0.,0.,0.,0.);
        TLorentzVector gamma[4];

        for(int i=0;i<4;i++)
        {
            double x = coord[i][0];
            double y = coord[i][1];
            double z = coord[i][2];
            double E = energ[i];

            TVector3 r(
                x - Vp[0],
                y - Vp[1],
                z - Vp[2]);

            TVector3 dir = r.Unit();

            gamma[i].SetPxPyPzE(
                E*dir.X(),
                E*dir.Y(),
                E*dir.Z(),
                E);

            KS += gamma[i];
        }

        //-------------------------
        // KS from KL crash
        //-------------------------

        TLorentzVector KScr;

        KScr.SetPxPyPzE(
            pshortcr[0],
            pshortcr[1],
            pshortcr[2],
            pshortcr[3]);

        double deltaE = KScr.E() - KS.E();
        double deltaPx = KScr.Px() - KS.Px();
        double deltaPy = KScr.Py() - KS.Py();
        double deltaPz = KScr.Pz() - KS.Pz();

        hDeltaEData->Fill(deltaE,  wData);
        hDeltaPxData->Fill(deltaPx, wData);
        hDeltaPyData->Fill(deltaPy, wData);
        hDeltaPzData->Fill(deltaPz, wData);


        TVector3 betaKS = KScr.BoostVector();

        TLorentzVector gammaKSframe[4];

        for(int i = 0; i < 4; i++)
        {
            gammaKSframe[i] = gamma[i];

            // transformation to KS rest frame
            gammaKSframe[i].Boost(-betaKS);
        }

        int pairs[3][4] = {
            {0,1,2,3},
            {0,2,1,3},
            {0,3,1,2}
        };

        double bestChi2 = 1e30;
        int bestCombination = -1;

        double bestMass1 = -1.;
        double bestMass2 = -1.;
        double bestAngle = -1.;

        // LOOP OVER 3 POSSIBLE pi0-pi0 COMBINATIONS
        for(int c = 0; c < 3; c++)
        {
            int i1 = pairs[c][0];
            int i2 = pairs[c][1];
            int i3 = pairs[c][2];
            int i4 = pairs[c][3];

            // pi0 four-momenta
            TLorentzVector pion1 = gammaKSframe[i1] + gammaKSframe[i2];
            TLorentzVector pion2 = gammaKSframe[i3] + gammaKSframe[i4];

            // reconstructed pi0 masses
            double m1 = pion1.M();
            double m2 = pion2.M();

            // angle between pi0 momenta in KS rest frame
            double angle = pion1.Vect().Angle(pion2.Vect()) * 180.0 / TMath::Pi();

            // --------------------------------------------------------
            // CHI2
            // --------------------------------------------------------

            double chi2Mass1 = pow((m1 - M_PI0)/ pionMass1SigmaData,2);
            double chi2Mass2 = pow((m2 - M_PI0)/ pionMass2SigmaData,2);

            double chi2Angle = pow((angle - 180.0)/ pionAngleSigmaData,2);

            double sumGammaE = 0.0;
            double sumGammaPx = 0.0;
            double sumGammaPy = 0.0;
            double sumGammaPz = 0.0;

            for(int i = 0; i < 4; i++)
            {
                sumGammaE  += gamma[i].E();
                sumGammaPx += gamma[i].Px();
                sumGammaPy += gamma[i].Py();
                sumGammaPz += gamma[i].Pz();
            }

            double deltaE = KScr.E() - sumGammaE;
            double chi2Energy = pow(deltaE / sigmaEKS_Data,2);

            double deltaPx = KScr.Px() - sumGammaPx;
            double chi2Px = pow(deltaPx / sigmaPxKS_Data,2);

            double deltaPy = KScr.Py() - sumGammaPy;
            double chi2Py = pow(deltaPy / sigmaPyKS_Data,2);

            double deltaPz = KScr.Pz() - sumGammaPz;
            double chi2Pz = pow(deltaPz / sigmaPzKS_Data,2);


            double chi2 = chi2Mass1 + chi2Mass2 + chi2Angle + chi2Energy                    
                         + chi2Px + chi2Py + chi2Pz;

            // choose the best combination

            if(chi2 < bestChi2)
            {
                bestChi2 = chi2;
                bestCombination = c;

                bestMass1 = m1;
                bestMass2 = m2;
                bestAngle = angle;
            }
        }

        // SAVE BEST COMBINATION

        if(bestCombination >= 0)
        {
            hPionMass1Data->Fill(bestMass1, wData);
            hPionMass2Data->Fill(bestMass2, wData);

            hPionAngleData->Fill(bestAngle, wData);

            hChi2_2piData->Fill(bestChi2, wData);
        }
        
        // Fill histograms
        hMassData->Fill(KS.M(),wData);
        hEKS4GammaData->Fill(KS.E(),wData);
        hDeltaENormData->Fill(deltaE / sigmaEKS_Data, wData);
        hBetaData->Fill(beta,wData);
        hPosoEnergyData->Fill(poso[4],wData);
        hBetaVsEcrashData->Fill(beta, poso[4], wData);

        double tGamma[10];

        for(int i = 0; i < npronti; i++)
        {
            double R = coord[i][3];   // cm
            double t = coord[i][4];   // ns

            tGamma[i] = t - R/c;

            hTGammaData->Fill(tGamma[i],wData);
        }

        // WSZYSTKIE RÓŻNICE CZASOWE MIĘDZY KLASTRAMI

        double maxDeltaT = 0.0;

        for(int i=0; i<npronti; i++) {

            for(int j=i+1; j<npronti; j++) {

                double deltaT = tGamma[i] - tGamma[j];

                hDeltaTData->Fill(deltaT,wData);

                double absDeltaT = fabs(deltaT);

                if(absDeltaT > maxDeltaT)
                    maxDeltaT = absDeltaT;
            }
        }

        hDeltaTMaxData->Fill(maxDeltaT,wData);

        double Rmin = 1e9;

        for(int i = 0; i < npronti; i++) {

            for(int j = i + 1; j < npronti; j++) {

                double dx = coord[i][0] - coord[j][0];
                double dy = coord[i][1] - coord[j][1];
                double dz = coord[i][2] - coord[j][2];

                double distance = sqrt(dx*dx + dy*dy + dz*dz);

                if(distance < Rmin)
                    Rmin = distance;
            }
        }

        //if(Rmin < 1e8)
            hRminData->Fill(Rmin,wData);

    }

/////////////////////////////////////////////////////////////////////////////

cout << "\n===== EFFICIENCY COUNTS =====" << endl;

cout << "Before (npronti 0-5):  " << nBefore_0_5 << endl;
cout << "Before (npronti 6-10): " << nBefore_6_10 << endl;
cout << "Before (total):        " << nBefore << endl;

cout << "After (npronti 0-5):   " << nAfter_0_5 << endl;
cout << "After (npronti 6-10):  " << nAfter_6_10 << endl;
cout << "After (total):         " << nAfter << endl;

cout << "Efficiency: "
     << 100.0 * nAfter / nBefore << " %" << endl;

// cout << endl;
// cout << "=== CUT CHECK MC ===" << endl;
// cout << "All events          : " << nAllEventsMC << endl;
// cout << "After track veto    : " << nAfterTrackVetoMC << endl;
// cout << "After ecltag        : " << nAfterECLMC << endl;
// cout << "After filfowd       : " << nAfterFilfowdMC << endl;
// cout << "After crflag        : " << nAfterCrflagMC << endl;
// cout << "After vetocos       : " << nAftervetocosMC << endl;
// cout << "After npronti       : " << nAfterNprontiMC << endl;
//cout << "After kl crash energy cut    : " << nAfterCorrKLCrashEnergyMC << endl;
//cout << "After beta          : " << nAfterBetaMC << endl;
// cout << "After phiwordmc = 1034 without vetocos : " << nAfterPhiwordmcRowne << endl;
// cout << "After phiwordmc /= 1034 without vetocos : " << nAfterPhiwordmcRozne << endl;

// cout << "After kswordmc = 1799 without vetocos : " << nAfterKswordmcRowne << endl;
// cout << "After kswordmc /= 1799 without vetocos : " << nAfterKswordmcRozne << endl;

// cout << endl;
// cout << "=== CUT CHECK DATA ===" << endl;
// cout << "All events          : " << nAllEventsData << endl;
// cout << "After track veto    : " << nAfterTrackVetoData << endl;
// cout << "After ecltag        : " << nAfterECLData << endl;
// cout << "After filfowd       : " << nAfterFilfowdData << endl;
// cout << "After crflag        : " << nAfterCrflagData << endl;
// cout << "After vetocos       : " << nAftervetocosData << endl;
// cout << "After npronti       : " << nAfterNprontiData << endl;
//cout << "After kl crash energy cut: " << nCutData << endl;
//cout << "After beta          : " << nAfterBetaData << endl;


TFile fout(output,"RECREATE");
fout.cd();

    hMassMC->Write();
    // hPxMC->Write();
    // hPyMC->Write();
    // hPzMC->Write();
    // hPMC->Write();

    hMassData->Write();
    // hPxData->Write();
    // hPyData->Write();
    // hPzData->Write();
    // hPData->Write();

    hDeltaPxMC->Write();
    hDeltaPxData->Write();
    hDeltaPyMC->Write();
    hDeltaPyData->Write();
    hDeltaPzMC->Write();
    hDeltaPzData->Write();

    hBetaMC->Write();
    hBetaData->Write();
    hPosoEnergyMC->Write();
    hPosoEnergyData->Write();
    // hNprontiMC->Write();
    // hNprontiData->Write();

    hRminMC->Write();
    hRminData->Write();

    hDeltaTMaxMC->Write();
    hDeltaTMaxData->Write();
    hDeltaTMC->Write();
    hDeltaTData->Write();
    hTGammaMC->Write();
    hTGammaData->Write();

    hChi2_2piMC->Write();
    hChi2_2piData->Write();
    hPionAngleMC->Write();
    hPionAngleData->Write();
    hPionMass1MC->Write();
    hPionMass1Data->Write();
    hPionMass2MC->Write();
    hPionMass2Data->Write();
    hDeltaEMC->Write();
    hDeltaEData->Write();
    hBetaVsEcrashMC->Write();
    hBetaVsEcrashData->Write();

    hEKS4GammaMC->Write();
    hEKS4GammaData->Write();
    hDeltaENormMC->Write();
    hDeltaENormData->Write();

fout.Close();

}
