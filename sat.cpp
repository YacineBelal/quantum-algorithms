
#include <iostream>
#include <cstdlib>
#include <tuple>
#include <cmath>
#include <vector>
#include <bitset>
#include "qpp.h"


using namespace std;


int oracle(unsigned int x);

int main(){
    using namespace qpp;
    idx n=3;
    idx N= pow(2,n);
    vector<idx> dims(n,2);

    ket psi=mket(n2multiidx(0,dims));
    psi = (kronpow(gt.H,n) * psi).eval();
    
   

    cmat G = 2 * prj(psi) - gt.Id(N); 
 
  // on signe les états recherchés (qui sont donc solutions de la formule) 
   for(idx x=0;x<N;x++)
    {
      psi(x) = pow(-1,oracle(x)) * psi(x);
       
    }   
    // On applique l'opérateur de Grover pour renforcer la probabilité d'obtenir l'une des solutions viables.
    psi = (G * psi).eval();
    

   

    // pour finir, on mesure l'état du système qui va probablement s'effondrer dans l'un des états recherchés.
    auto measured = measure(psi,gt.Id(N));

    idx result = std::get<RES>(measured);
    
    std::cout << "solution trouvée :" << result << " -> ";
    std::cout << disp(n2multiidx(result, dims), " ") << '\n'; 
}


int oracle(unsigned int x)
{
    std::bitset<3>binary(x);
    if((not binary[0] or not binary[1] or not binary[2]) and (binary[0] or not binary[1] or binary[2]) 
    and (binary[0] or binary[1] or not binary[2]) and (binary[0] or not binary[1] or not binary[2]) and (not binary[0] or binary[1] or binary[2]))  
    return 1;
    return 0;

}


