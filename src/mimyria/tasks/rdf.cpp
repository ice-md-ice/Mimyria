#include "../pch.hpp"
#include "task.hpp"
#include "box.hpp"
#include <cmath>

class RDF:public Task
{

    public:
        RDF()
        {
        }
        
        virtual void onFrame(FramePtr pFrame) override
        {
            if(pFrame->m_vPositions.empty() || pFrame->m_sSymbols.empty())
                THROW(std::runtime_error, "Positions and/or atoms are not available");
            //copy contents
            // m_vPos = pFrame->m_vPositions;
            //init arr of indices of ref atoms
            if(m_vRef_ids.empty())
                for(size_t x =0;x<pFrame->m_sSymbols.size();++x){
                    if(pFrame->m_sSymbols[x]==m_sRef){
                        m_vRef_ids.push_back(x);
                    }
                }
            //if indices are empty init vector    
            if(m_vOpp_ids.empty())
                for(size_t x =0;x<pFrame->m_sSymbols.size();++x){
                    if(pFrame->m_sSymbols[x]==m_sOpp){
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
                auto pos1 = m_vRef_ids[a];
                for(int rr = 0; rr<600;++rr){
                    for(size_t b = 0; b<m_vOpp_ids.size();++b){
                        auto pos2=m_vOpp_ids[b];
                        auto dis = (pFrame->m_pBox->pbc(pFrame->m_vPositions[pos1]-pFrame->m_vPositions[pos2]));
                        auto d = dis.norm();   
                        if(d<rr*0.05+0.05 && d>=rr*0.05){
                            m_dDist[rr*0.05]+=1;
                        }
                    }
                }
            }
            if (nFrame%10==0)
                {std::cout<<nFrame<<std::endl;
                }
            ++nFrame;
            
        }
         virtual void setup(ConfigFilePtr pCF, ConfigFile::SectionPtr pSec) override
        {
            // get out file name
            m_sRef = pCF->get(pSec, "c1");
            m_sOpp = pCF->get(pSec, "c2");

            m_sOutFn = m_sRef+m_sOpp+".dat";

        }
        virtual void  onTrajectoryFinished() override
        {
            std::map<double,int>::iterator it;
            for(it = m_dDist.begin();it!=m_dDist.end();it++)
            {
                it->second=it->second/(4/3*3.1415*(pow((it->first+0.05),3)-pow((it->first),3)))/nFrame;
            }
            write_rdf();
        }
    private:
        std::vector<Eigen::Vector3d> m_vPos;
        std::string m_sOpp;//counting # of atoms
        std::string m_sRef;//reference atom
        std::vector<int> m_vRef_ids;
        std::vector<int> m_vOpp_ids;
        std::map<double,int> m_dDist;  
        std::string m_sOutFn;
        int nFrame=0;
        void write_rdf()
        {
            // write to file
            std::ofstream ofs(m_sOutFn, std::ios::trunc);
            std::cout<<"WRITING TO RDF.OUT"<<std::endl;
            std::map<double,int>::iterator it;
            for(it = m_dDist.begin();it!=m_dDist.end();it++)
            {
                ofs << it->first <<" "<<it->second<<"\n";
            }
        }


};
REGISTER(registry::TaskFactory, "rdf", RDF);