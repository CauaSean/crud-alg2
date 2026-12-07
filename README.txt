================================================================================
UNIVERSIDADE FEDERAL DE UBERLANDIA (UFU)
FACULDADE DE COMPUTAÇÃO (FACOM) - BACHARELADO EM SISTEMAS DE INFORMAÇÃO
DISCIPLINA: FACOM32201 - Algoritmos e Programação II
PROFESSOR: Dr. Thiago Pirola Ribeiro
TRABALHO PRÁTICO: Sistema de Gerenciamento de Vendas de Velas
================================================================================

1. INTEGRANTES DO GRUPO
--------------------------------------------------------------------------------
- [Cauã Sean Rezende de Medeiros] - Matricula: [12421BSI385]
- [Gabriel Mendes Maimone] - Matricula: [12611BSI244]
- [Iara Castro Couto] - Matricula: [12611BSI231]
- [Luís Gustavo Gomes de Loiola] - Matricula: [12421BSI353]
- [Samuel Silva Carvalho Santos] - Matricula: [12611BSI252]

2. ESTRUTURA DOS ARQUIVOS DO PROJETO
--------------------------------------------------------------------------------
- main.c     : Código-fonte principal contendo as estruturas, menus, CRUDs,
               controle de alocação dinâmica, consultas
               e geração de relatórios.
- pessoas.bin: Arquivo binário pre-preenchido com registros da estrutura Pessoa.
- velas.bin  : Arquivo binario pre-preenchido com registros da estrutura Velas.
- vendas.bin : Arquivo binario pre-preenchido com registros da estrutura Vendas.

Arquivos gerados dinamicamente pelo menu de Relatórios:
- relatorio_data.txt      : Vendas realizadas a partir de uma data informada.
- relatorio_cliente.txt   : Histórico de compras de um cliente específico.
- relatorio_tipo_cera.txt : Vendas filtradas por tipo de cera.

3. INFORMAÇÕES IMPORTANTES PARA CORREÇÃO E TESTES
--------------------------------------------------------------------------------
- Persistência: Os vetores sao carregados automaticamente dos arquivos .bin ao
  iniciar o programa e salvos novamente ao selecionar a opção "8 - Sair".
- Formatação das entradas no teclado:
  * CPF: 11 digitos numéricos, sem pontos ou traços (ex: 12345678900).
  * Telefone: 11 digitos numéricos, sem parenteses ou traços (ex: 34999998888).
  * Tipo de Pessoa: 'C' (Cliente) ou 'V' (Vendedor) - letras maiusculas.
  * Tipo de Cera: 'P' (Parafina), 'S' (Soja) ou 'A' (Abelha) - letras maiúsculas.
  * ID Vela: Apenas valores inteiros maiores ou iguais a 0.
  * Data: Formato DD/MM/AAAA com 10 caracteres (ex: 06/12/2026).
- Integridade Referencial:
  * Vendas só podem ser cadastradas para pessoas do tipo 'C' (Cliente) e IDs de
    velas previamente cadastrados.
  * Pessoas e velas vinculadas a alguma venda não podem ser removidas, nem uma
    pessoa com vendas pode ter seu tipo alterado de 'C' para 'V'.
================================================================================