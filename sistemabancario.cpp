#include <iostream>
#include <string>
using namespace std;


// classe que representa um cliente
class Cliente{
private:
    string nome;
    string cpf;

public:
    // construtor que inicia o nome e cpf
    Cliente(const string& nome, const string& cpf) : nome(nome), cpf(cpf) {}

    // getters para acessa atributos privados
    string getNome() const {
        return nome;
    }

    string getCpf() const {
        return cpf;
    }
};

// classe pra representar uma Conta Bancária
class ContaBancaria{
private:
    int numero;
    double saldo;
    Cliente titular;

public:
    // construtor: inicia o número da conta e o titular (padrão zero)
    ContaBancaria(int numero, const Cliente& titular, double saldoInicial = 0.0)
        : numero(numero), titular(titular), saldo(saldoInicial) {}

    // método: deposita algum valor na conta
    void depositar(double valor) {
        if (valor > 0) {
            saldo += valor;
            cout << "Foi realizado um depósito de R$ " << valor << " na conta " << numero << "." << endl;
        } else {
            cout << "Não é possível depositar este valor." << endl;
        }
    }

    // método: saca um valor da conta
    void sacar(double valor) {
        if (valor > 0) {
            if (saldo >= valor) {
                saldo -= valor;
                cout << "Foi realizado um saque de R$ " << valor << " na conta " << numero << "!" << endl;
            } else {
                cout << "Saldo insuficiente." << endl;
            }
        } else {
            cout << "Não é possível sacar este valor." << endl;
        }
    }

    // para transferir um valor para outra conta (sobrecarga 1)
    void transferir(double valor, ContaBancaria &destino) {
        if (valor > 0) {
            if (saldo >= valor) { 
                saldo -= valor;
                destino.depositar(valor);
                cout << "Foi transferidp R$ " << valor << " da conta " << numero << " para a conta " << destino.numero << endl;
            } else {
                cout << "Saldo insuficiente para transferencia." << endl;
            }
        } else {
            cout << "Não é possível transferir este valor." << endl;
        }
    }

    // para transferir um valor dividido entre duas contas de destino (sobrecarga 2)
    void transferir(double valor, ContaBancaria &destino1, ContaBancaria &destino2) {
        if (valor > 0) {
            if (saldo >= valor) {
                double valorDividido = valor/2.0;
                saldo -= valor;
                destino1.depositar(valorDividido);
                destino2.depositar(valorDividido);
                cout << "Foi tranferido R$ " << valorDividido << " para cada conta (" << destino1.numero << " e " << destino2.numero << ") da conta " << numero << endl;
            } else {
                cout << "Saldo insuficiente para transferencia." << endl;
            }
        } else {
            cout << "Não é possível transferir este valor." << endl;
        }
    }

    // exibe o saldo atual da conta
    void exibirSaldo() const {
        cout << "O saldo atual da conta é " << numero << "R$ " << saldo << endl;
    }

    // exibe as informações do titular e da conta
    void exibirInformacoes() const {
        cout << "Titular: " << titular.getNome() << ", CPF: " << titular.getCpf() << endl;
        cout << "Numero da Conta: " << numero << ", Saldo: R$ " << saldo << endl;
    }
};

int main() {
    // Criando os clientes
    Cliente cliente1("Mateus", "111.111.111-11");
    Cliente cliente2("Marcos", "222.222.222-22");
    Cliente cliente3("Lucas", "333.333.333-33");

    // Criando contas bancárias
    ContaBancaria conta1(1001, cliente1, 1000.0);
    ContaBancaria conta2(1002, cliente2);
    ContaBancaria conta3(1003, cliente3);

    // Imprimi na tela o saldo inicial da conta de Mateus
    conta1.exibirSaldo();

    // Mateus transfere R$ 100,00 para MARCOS
    conta1.transferir(100.0, conta2);

    // mateus transfere R$ 300,00 divididos entre Marcos e Lucas
    conta1.transferir(300.0, conta2, conta3);

    // exibe os saldos finais
    cout << endl;
    conta1.exibirInformacoes();
    conta2.exibirInformacoes();
    conta3.exibirInformacoes();

    return 0;
}