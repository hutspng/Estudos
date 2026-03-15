# ============================================================
# VARIÁVEIS EM ELIXIR
# ============================================================

# ------------------------------------------------------------
# 1. DECLARAÇÃO E ATRIBUIÇÃO (BINDING)
# ------------------------------------------------------------
# Em Elixir, usamos o operador = para vincular (bind) um valor a uma variável.
# Nomes de variáveis começam com letra minúscula ou underscore.

nome = "Elixir"
idade = 15
versao = 1.18
ativo = true

IO.puts("Nome: #{nome}")
IO.puts("Idade: #{idade}")
IO.puts("Versão: #{versao}")
IO.puts("Ativo: #{ativo}")

# ------------------------------------------------------------
# 2. REBINDING (RE-VINCULAÇÃO)
# ------------------------------------------------------------
# Elixir permite re-vincular uma variável a um novo valor.
# Os dados originais são imutáveis, mas a variável pode apontar para um novo valor.

x = 10
IO.puts("x = #{x}")

x = 20   # re-vinculação permitida
IO.puts("x re-vinculado = #{x}")

x = x + 5
IO.puts("x + 5 = #{x}")

# ------------------------------------------------------------
# 3. OPERADOR = É PATTERN MATCHING, NÃO ATRIBUIÇÃO
# ------------------------------------------------------------
# O = em Elixir é o operador de match. Para variáveis simples, funciona
# como atribuição, mas com estruturas ele faz desestruturação.

{a, b, c} = {1, 2, 3}
IO.puts("a=#{a}, b=#{b}, c=#{c}")

[head | tail] = [10, 20, 30, 40]
IO.puts("head=#{head}, tail=#{inspect(tail)}")

%{chave: valor} = %{chave: "Olá"}
IO.puts("valor = #{valor}")

# ------------------------------------------------------------
# 4. OPERADOR PIN (^) — IMPEDE RE-VINCULAÇÃO
# ------------------------------------------------------------
# Use ^ para comparar o valor existente da variável em vez de re-vincular.

y = 42
{^y, z} = {42, 99}   # ^y exige que o valor seja 42
IO.puts("y=#{y}, z=#{z}")

# O código abaixo causaria erro em runtime pois 10 != 42:
# {^y, _} = {10, 99}

# ------------------------------------------------------------
# 5. VARIÁVEL ANÔNIMA (_)
# ------------------------------------------------------------
# Use _ (ou _nome) para ignorar valores desnecessários no pattern matching.

{_, segundo, _} = {"ignorado", "importante", "ignorado"}
IO.puts("segundo = #{segundo}")

[_primeiro | resto] = [1, 2, 3, 4]
IO.puts("resto = #{inspect(resto)}")

# _ pode ser usada múltiplas vezes sem conflito
{_, _} = {1, 2}

# ------------------------------------------------------------
# 6. CONVENÇÕES DE NOMENCLATURA
# ------------------------------------------------------------
# snake_case para variáveis comuns
nome_completo = "José Silva"

# Prefixo _ para indicar variável intencionalmente não usada
_temporario = "não utilizado"

# Variáveis podem usar ? e ! em átomos, mas não em variáveis
# (esses sufixos são convenção para funções)

IO.puts("nome_completo = #{nome_completo}")

# ------------------------------------------------------------
# 7. TIPOS QUE UMA VARIÁVEL PODE CONTER
# ------------------------------------------------------------

inteiro    = 42
flutuante  = 3.14
booleano   = false
atomo      = :ok
string     = "texto"
lista      = [1, 2, 3]
tupla      = {:ok, "resultado"}
mapa       = %{a: 1, b: 2}
binario    = <<1, 2, 3>>
nulo       = nil

IO.puts("inteiro   : #{inteiro}")
IO.puts("flutuante : #{flutuante}")
IO.puts("booleano  : #{booleano}")
IO.puts("atomo     : #{atomo}")
IO.puts("string    : #{string}")
IO.puts("lista     : #{inspect(lista)}")
IO.puts("tupla     : #{inspect(tupla)}")
IO.puts("mapa      : #{inspect(mapa)}")
IO.puts("binario   : #{inspect(binario)}")
IO.puts("nulo      : #{inspect(nulo)}")

# ------------------------------------------------------------
# 8. ESCOPO DE VARIÁVEIS
# ------------------------------------------------------------
# Variáveis em Elixir têm escopo léxico.
# Variáveis definidas dentro de blocos (if, case, etc.) VAZAM para o escopo externo
# se o bloco for executado — diferente de muitas linguagens.

resultado =
  if true do
    "verdadeiro"
  else
    "falso"
  end

IO.puts("resultado do if = #{resultado}")

# Variáveis em funções anônimas NÃO vazam para o escopo externo
soma = fn a, b -> a + b end
IO.puts("soma(3, 4) = #{soma.(3, 4)}")

# ------------------------------------------------------------
# 9. IMUTABILIDADE DOS DADOS
# ------------------------------------------------------------
# Os dados em si são imutáveis; transformações criam novas cópias.

lista_original = [1, 2, 3]
lista_nova = [0 | lista_original]   # nova lista, original intacta

IO.puts("original : #{inspect(lista_original)}")
IO.puts("nova     : #{inspect(lista_nova)}")

# ------------------------------------------------------------
# 10. MÚLTIPLAS CLÁUSULAS COM MATCH
# ------------------------------------------------------------
# Pattern matching em case usa variáveis locais por cláusula

status = {:error, "arquivo não encontrado"}

case status do
  {:ok, msg}    -> IO.puts("Sucesso: #{msg}")
  {:error, msg} -> IO.puts("Erro: #{msg}")
  _             -> IO.puts("Desconhecido")
end
