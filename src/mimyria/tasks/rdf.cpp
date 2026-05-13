#include "../pch.hpp"
#include "task.hpp"
#include "box.hpp"

class RDF:public Task
{

    public:
        RDF(std::string ref,std::string opp)
        {
            m_sRef = ref;
            m_sOpp = opp;
        }
        
        virtual void onFrame(FramePtr pFrame) override
        {
            if(pFrame->m_vPositions.empty() || pFrame->m_sSymbols.empty())
                THROW(runtime_error, "Positions and/or atoms are not available");
            //copy contents
            m_vPos = pFrame->m_vPositions;
            //init arr of indices of ref atoms
            if(m_vRef_ids.empty())
                for(size_t x =0;x<pFrame->m_sSymbols.size();++x){
                    if(m_sSymbols[x]==ref){
                        m_vRef_ids.push_back(x);
                    }
                }
            //if indices are empty init vector    
            if(m_vOpp_ids.empty())
                for(size_t x =0;x<pFrame->m_sSymbols.size();++x){
                    if(m_sSymbols[x]==opp){
                        m_vOpp_ids.push_back(x);
                    }
                }       
            //init map; # atoms at dist r    
            if(m_dDist.empty()){
                for(int rr = 0; rr<600;++rr){
                    m_dDist.insert({rr*0.05,0});
                }
            }
            //count # of relevant atoms
            for(size_t a = 0; a<m_vRef_ids.size();++a){
                for(int rr = 0; rr<600;++rr){
                    for(size_t b = 0; b<m_vOpp_ids.size();++b){
                        auto d = (pFrame->m_pBox.pbc(m_vPos[a]-m_vPos[b])).norm();
                        if(d<rr*0.05+0.05 && d>=rr*0.05){
                            m_dDist[rr*0.05]+=1;
                        }
                    }
                }
            }

            
        }
         virtual void setup(ConfigFilePtr pCF, ConfigFile::SectionPtr pSec) override
        {
            // get out file name
            m_sOutFn = pCF->get(pSec, "rdf_out");
            cerr << "# Writing rdf to: " << m_sOutFn << endl;
        }
        virtual void  onTrajectoryFinished() override
        {
            const auto N = m_vPos.size();
            if(N == 0){
                std::cerr <<"# Length of data series is 0 (no frames read), nothing to do...\n";
                return;
            }
            //write_cf();
        }
    private:
        std::vector<Eigen::Vector3d> m_vPos;
        std::string m_sOpp;
        std::string m_sRef;
        std::vector<int> m_vRef_ids;
        std::vector<int> m_vOpp_ids;
        std::map<double,int> m_dDist;  
        //TODO
        void write_cf()
        {
            // write to file
            ofstream ofs(m_sOutFn, ios::trunc);
            ofs << "# Correlation function after " << m_nTrajectories << " trajectories\n";
            ofs << "# Time | AC(x) | AC(y) | AC(z)\n";
            for(size_t i = 0; i < m_aadCorrFunc[0].getNumFrames(); ++i)
            {
                ofs << i << " ";
                for(size_t k = 0; k < 3; ++k)
                    ofs << m_aadCorrFunc[k][i] << " ";
                ofs << "\n";
            }
        }


}