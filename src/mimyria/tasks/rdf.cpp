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
            m_vPos = pFrame->m_vPositions;//copy contents
            if(m_vRef_ids.empty())
                for(size_t x =0;x<pFrame->m_sSymbols.size();++x){
                    if(m_sSymbols[x]==ref){
                        m_vRef_ids.push_back(x);
                    }
                }
            if(m_vOpp_ids.empty())//if indices are empty init vector
                for(size_t x =0;x<pFrame->m_sSymbols.size();++x){
                    if(m_sSymbols[x]==opp){
                        m_vOpp_ids.push_back(x);
                    }
                }       
            if(m_dDist.empty()){
                double r = 0;
                for()
            }
            for(size_t a = 0; a<m_vRef_ids.size();++a){
                double r = 0;
                for(size_t b = 0; b<m_vOpp_ids.size();++b){
                    auto d = (pFrame->m_pBox.pbc(m_vPos[a]-m_vPos[b])).norm()
                    if(d<r+0.05 && d>=r){

                    }
                }
            }
            
        }
        virtual void setup;
        virtual void  onTrajectoryFinished() override
        {
            
        }
    private:
        std::vector<Eigen::Vector3d> m_vPos;
        std::string m_sRef;
        std::string m_sOpp;
        std::vector<int> m_vRef_ids;
        std::vector<int> m_vOpp_ids;
        std::map<double,int> m_dDist;  

}