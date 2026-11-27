
#include <iostream>
#include <tuple>
#include <cmath>
#include <vector>

#include "qpp.h"


using namespace std;

int main() {
    using namespace qpp;
    idx n = 4 ;
    vector<idx> dims(n,2);

    cout << " nombre de qubits :" << n << endl;
    idx N = pow(2,n);
    cout << " nombre d'élements dans la base de données : " << N << endl;
    idx cherche = randidx(0,N-1);
    cout << "l'élement recherché = " << cherche << endl;

   
    
    // on crée le registre de qubits initialisés à 0 se basant sur une matrice initialisée à 0
    ket psi = mket(n2multiidx(0,dims));
    //cout << disp(psi) << endl;

    // on mets les qubits en superposition équiprobable en multipliant instantanément tous les qubits par l'opérateur de hadamard
    psi = (kronpow(gt.H,n) * psi).eval();
   // cout << disp(psi) << endl;

    // on crée l'opérateur de grover
    cmat G = 2 * prj(psi) - gt.Id(N); 

    /* on calcule le nombre de fois ou il faudra signer l'état recherché puis appliquer l'opérateur de grover
    ce qui égal à pi / 4 * la racine de N, démontré dans le rapport */  

    idx nbqueries = ceil(pi / 4 * sqrt(N));
    cout << " On fera des translations au nombre de : " << nbqueries << endl;
    
  for(idx i=0;i<nbqueries;i++)
    {
    // on signe l'état recherché 
    psi(cherche)= -psi(cherche);
    // on applique l'opérateur de grover pour augmenter l'amplitude de probabilité d'etre dans l'état recherché. 
    psi = (G * psi).eval();
    }

    // pour finir, on mesure l'état du système qui va probablement s'effondrer dans l'état recherché.
    auto measured = measure(psi,gt.Id(N));

    std::cout << ">> Probabilité du l'état recherché : "
              << std::get<PROB>(measured)[cherche] << '\n';
    std::cout << ">> Probabilité de tous les états: ";
    std::cout << disp(std::get<PROB>(measured), ", ") << '\n';

   

    idx result = std::get<RES>(measured);
    if (result == cherche)
        std::cout << "état trouvé! ";
    else
        std::cout << "état non trouvé ";
    std::cout << result << " -> ";
    std::cout << disp(n2multiidx(result, dims), " ") << '\n'; 

}
