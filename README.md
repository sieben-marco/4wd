# Carrinho 4WD - Guia Completo Passo a Passo

Um carrinho robótico de 4 rodas que você monta do zero e pilota pelo navegador
do celular ou computador - **sem precisar de internet** e **sem baixar nenhum
aplicativo**.

O "cérebro" do carrinho (**NodeMCU ESP8266**) cria uma rede Wi-Fi própria. Você
conecta seu celular nessa rede, abre uma página no navegador e dirige o
carrinho tocando nas setas na tela.

```
┌──────────────┐      Wi-Fi local      ┌──────────────┐
│  Celular /   │ ────────────────────► │  NodeMCU     │      ┌─────────────┐
│  Navegador   │   192.168.4.1         │  ESP8266     │ ───► │ Ponte H     │ ──► 4 motores
│              │ ◄──────────────────── │  (cérebro)   │      │ L298N       │     (4 rodas)
└──────────────┘      resposta         └──────────────┘      └─────────────┘
```

> **Nunca mexeu com eletrônica ou programação?** Sem problema! Este guia foi
> escrito passo a passo, explicando cada peça, cada fio e cada clique na tela.
> Se você já tem experiência e quer ir direto para a parte técnica, pule para a
> [Referência técnica](#referência-técnica).

---

## Sumário

1. [Antes de começar: o que é cada peça?](#1-antes-de-começar-o-que-é-cada-peça)
2. [Lista completa de materiais e ferramentas](#2-lista-completa-de-materiais-e-ferramentas)
3. [Passo 1 - Cortar e montar a carcaça (Chassi)](#3-passo-1--cortar-e-montar-a-carcaça-chassi)
4. [Passo 2 - Preparar o computador (Arduino IDE)](#4-passo-2--preparar-o-computador-arduino-ide)
5. [Passo 3 - Enviar o código para o NodeMCU (Gravação)](#5-passo-3--enviar-o-código-para-o-nodemcu-gravação)
6. [Passo 4 - Ligar os fios (Montagem elétrica)](#6-passo-4--ligar-os-fios-montagem-elétrica)
   - [Diagrama 1 - Duas fontes: Bateria 9V + Power Bank 5V](#opção-1--como-montamos-neste-projeto-bateria-9v--power-bank-5v)
   - [Diagrama 2 - Fonte única ideal: 2× 18650 / Li-Po 2S / 6× AA](#opção-2--montagem-ideal-com-fonte-única-2-18650-li-po-2s-ou-6-aa)
7. [Passo 5 - Ligar e pilotar pelo celular](#7-passo-5--ligar-e-pilotar-pelo-celular)
8. [Solução de problemas (FAQ)](#8-solução-de-problemas-faq)
9. [Referência técnica](#referência-técnica)

---

## 1. Antes de começar: o que é cada peça?

Se você olhar os componentes em cima da mesa e não souber o que cada um faz,
este resumo traduz os nomes técnicos para o dia a dia:

| Peça | O que é (em linguagem simples) |
|---|---|
| **NodeMCU ESP8266** | É o **"cérebro"** do carrinho - uma plaquinha preta com Wi-Fi integrado. Ela cria a rede `Carrinho_4WD`, mostra a página com as setas no seu celular e avisa quando as rodas devem girar. |
| **Ponte H L298N** | É o **"músculo"** (a plaquinha vermelha). O cérebro não tem força elétrica para girar 4 motores sozinho; então ele manda sinais fracos para a Ponte H, e ela usa a energia da bateria para girar os motores para frente ou para trás. |
| **Motores CC (amarelinhos)** | São as **"pernas"** do carrinho - 4 motorzinhos com engrenagens dentro (caixa de redução) onde encaixamos as 4 rodas. |
| **Cabos jumper** | São fios coloridos com pontas prontas de encaixe (não precisa soldar!). Existem 3 tipos: **fêmea-fêmea** (dois buraquinhos, encaixam em pinos metálicos), **macho-fêmea** (um pino e um buraquinho) e **macho-macho** (dois pinos). |
| **Bornes** | São as **caixinhas azuis com parafusos** na placa vermelha (L298N). Você afroxa o parafuso com uma chave pequena, enfia a ponta metálica do fio dentro e aperta de volta. |
| **Jumpers `ENA` e `ENB`** | São **duas pecinhas pretas minúsculas** encaixadas sobre dois pares de pinos na borda da placa vermelha. **Deixe essas duas pecinhas encaixadas como vêm de fábrica!** Elas mantêm os motores habilitados. |
| **GND (Terra / Negativo / 0V)** | É o fio de **"retorno"** da eletricidade (equivalente ao polo `-` da pilha). Ligar o `GND` do NodeMCU ao `GND` da Ponte H é obrigatório para as duas placas se entenderem. |
| **Chassi e espaçadores** | É a **"carcaça"** de MDF ou acrílico onde parafusamos/prendemos os motores e apoiamos as placas. |

---

## 2. Lista completa de materiais e ferramentas

### Eletrônica
- **1× NodeMCU ESP8266** (modelo ESP-12E)
- **1× Módulo Ponte H Dupla L298N** *(mantenha os jumpers `ENA` e `ENB` colocados)*
- **4× Motores CC com caixa de redução** (tipo TT, 3V–6V, redução 1:48) - 2 para o lado esquerdo e 2 para o lado direito
- **4× Rodas** compatíveis com o eixo do motor CC TT
- **Cabos jumper:**
  - **4× fêmea-fêmea** (para ligar `D1`, `D2`, `D5` e `D6` do NodeMCU em `IN1..IN4` da Ponte H)
  - **1× macho-fêmea** (para ligar o pino `GND` do NodeMCU no borne azul `GND` da Ponte H - se preferir, pode usar um fio comum)
- **Fios flexíveis** (caso seus motores ainda não tenham fios soldados nos terminais)
- **Alimentação** - escolha **uma** das opções:
  - **Opção usada neste projeto (2 fontes):** 1× **Bateria 9V** (com clip conector) + 1× **Power Bank 5V** (carregador portátil de celular) com cabo **micro-USB**.
  - **Opção ideal (fonte única recarregável):** 1× **Bateria Li-Po 2S (7,4 V)** ou **2× baterias 18650 (7,4 V)** com suporte ou **pack de 6 pilhas AA recarregáveis (7,2 V)** (+ conversor *step-down* 5V recomendado).

### Estrutura e ferramentas
- **Chassi e espaçadores** cortados a laser (MDF 3 mm ou acrílico) usando os moldes da pasta [`recursos/`](recursos/)
- **Abraçadeiras plásticas (*enforca-gato*)**, fita dupla-face ou parafusos pequenos para prender as peças no chassi
- **1× Chave de fenda ou Philips pequena** (para apertar os parafusos dos bornes azuis da Ponte H)
- **1× Cabo micro-USB de dados** (atenção: precisa transferir dados, não apenas carregar celular!)
- **1× Computador** (Windows, macOS ou Linux) para gravar o código na placa
- **1× Celular, tablet ou computador** com Wi-Fi para pilotar o carrinho

---

## 3. Passo 1 - Cortar e montar a carcaça (Chassi)

Os desenhos vetoriais prontos para máquina de corte a laser estão na pasta
[`recursos/`](recursos/) deste repositório:

| Arquivo | O que é |
|---|---|
| [`recursos/4wd-chassi.svg`](recursos/4wd-chassi.svg) | Base do chassi 4WD com furações e encaixes (180 × 280 mm) |
| [`recursos/4wd-espaçador.svg`](recursos/4wd-espaçador.svg) | Espaçadores estruturais para a montagem |

**Como montar a parte física:**
1. Leve os dois arquivos `.svg` à máquina de corte a laser (laboratório maker / FabLab) e recorte em **MDF** ou **acrílico**.
2. Fixe os **4 motores amarelos** na parte inferior do chassi - **2 do lado esquerdo** e **2 do lado direito** - com os eixos apontando para fora.
3. Encaixe as **4 rodas** nos eixos dos motores.
4. Deixe o espaço superior do chassi livre para apoiar e prender a **Ponte H L298N**, o **NodeMCU ESP8266** e a **bateria/power bank** (você pode fixar com abraçadeiras plásticas ou fita dupla-face depois de testar os fios).

### Vídeo demonstrativo da montagem física

https://github.com/user-attachments/assets/a1b801e2-5186-4f94-875c-f244bfe86d25

> **Download / cópia offline:** caso o vídeo acima não carregue ou você queira
> baixá-lo para assistir sem internet, o arquivo `.mp4` também está salvo
> diretamente no repositório em
> [`recursos/montagem-fisica.mp4`](recursos/montagem-fisica.mp4).

---

## 4. Passo 2 - Preparar o computador (Arduino IDE)

A **Arduino IDE** é o programa gratuito que usamos no computador para enviar o
código (o "programa" do carrinho) para dentro do NodeMCU ESP8266.

### 4.1 Baixar os arquivos deste projeto (sem precisar saber Git)

1. No topo desta página no GitHub, clique no botão verde **`<> Code`**.
2. Clique em **`Download ZIP`** e salve o arquivo no seu computador.
3. Clique com o botão direito no arquivo `.zip` baixado e escolha **"Extrair tudo..."** (ou descompacte na sua pasta de Documentos).
4. **Passo muito importante:** a pasta extraída normalmente se chama `4wd-main`. **Renomeie essa pasta para exatamente `4wd`**.
   > *Por quê?* A Arduino IDE exige que a pasta tenha o **mesmo nome** do arquivo principal (`4wd.ino`) que está dentro dela.

### 4.2 Instalar a Arduino IDE

1. Acesse o site oficial: <https://www.arduino.cc/en/software>
2. Baixe a versão **Arduino IDE 2.x** para o seu sistema (Windows, macOS ou Linux) e instale clicando em *Avançar / Instalar* normalmente.
3. Abra a **Arduino IDE**.

### 4.3 Instalar o suporte à placa NodeMCU ESP8266

Por padrão, a Arduino IDE só conhece placas Arduino. Vamos ensiná-la a
reconhecer o nosso **NodeMCU ESP8266**:

1. No menu superior, clique em **Arquivo → Preferências** *(no macOS: Arduino IDE → Settings)*.
2. Procure o campo **URLs adicionais de Gerenciador de Placas** (*Additional Boards Manager URLs*).
3. Cole exatamente o endereço abaixo dentro desse campo e clique em **OK**:

   ```
   https://arduino.esp8266.com/stable/package_esp8266com_index.json
   ```

4. Agora clique em **Ferramentas → Placa → Gerenciador de Placas...** *(ou clique no ícone de plaquinha na barra lateral esquerda)*.
5. Na barra de busca, digite **`esp8266`**.
6. Encontre o pacote **`esp8266 by ESP8266 Community`** e clique em **INSTALAR**. Aguarde alguns minutos até aparecer *"INSTALLED"* *(projeto testado na versão 3.1.2)*.
7. Por fim, selecione o modelo da nossa placa em:
   **Ferramentas → Placa → esp8266 → `NodeMCU 1.0 (ESP-12E Module)`**.

### 4.4 Se o computador não reconhecer a placa ao ligar o USB (Drivers)

Quando você conectar o NodeMCU no computador, ele deve aparecer como uma porta
serial (por exemplo `COM3` ou `COM4` no Windows, ou `/dev/ttyUSB0` no Linux).
Se **nenhuma porta aparecer**:

1. **Troque o cabo micro-USB:** muitos cabos de celular servem **apenas para carregar** e não têm fios de dados dentro. Use um cabo USB de dados (como o de transferência de arquivos).
2. **Instale o driver USB do chip da sua placa** (especialmente no Windows): olhe o chip preto retangular perto da entrada USB do seu NodeMCU - normalmente está escrito **`CP2102`** (driver da Silicon Labs) ou **`CH340`** (driver WCH). Instale o driver correspondente e reinicie a Arduino IDE.

---

## 5. Passo 3 - Enviar o código para o NodeMCU (Gravação)

> **Dica:** faça esta etapa com o NodeMCU **solto** (sem bateria e sem fios
> ligados nele), conectado apenas ao computador pelo cabo micro-USB.

1. Na Arduino IDE, clique em **Arquivo → Abrir...**, entre na pasta `4wd` que você baixou e selecione o arquivo **`4wd.ino`**.
   - *Observação:* os outros 4 arquivos (`config.h`, `motores.h`, `rotas.h` e `web.h`) abrirão automaticamente em abas ao lado - você não precisa mexer em nada neles!
2. Conecte o **NodeMCU ESP8266** ao computador usando o cabo **micro-USB de dados**.
3. No menu **Ferramentas**, confira dois itens:
   - **Placa:** `NodeMCU 1.0 (ESP-12E Module)`
   - **Porta:** selecione a porta que apareceu ao conectar o cabo (ex.: `COM3`, `COM4` no Windows ou `/dev/ttyUSB0` no Linux).
4. Clique no botão **Carregar** (o ícone de **seta para a direita `→`** no canto superior esquerdo da janela).
5. Aguarde a barra de progresso chegar a **100%** e aparecer a mensagem de conclusão (*Done uploading* / *Hard resetting via RTS pin...*).

### Teste rápido de confiança (opcional, leva 1 minuto!)

Antes mesmo de ligar qualquer fio nos motores, com o NodeMCU ainda ligado no
cabo USB do computador:
1. Pegue seu celular, abra as configurações de **Wi-Fi** e procure a rede **`Carrinho_4WD`**.
2. Conecte usando a senha **`12345678`**.
3. Abra o navegador (Chrome ou Safari) e digite **`http://192.168.4.1`**.
4. Se aparecer a tela escura **CARRINHO 4WD** com as 4 setas e o pontinho verde *"Conectado"*, parabéns: **a programação deu 100% certo!** Agora já pode desconectar o cabo USB do computador.

---

## 6. Passo 4 - Ligar os fios (Montagem elétrica)

> **REGRA DE OURO DE SEGURANÇA:** faça **todas** as conexões abaixo com a
> bateria e o power bank **DESLIGADOS**. Só ligue a energia depois de conferir
> todos os fios no checklist final!

### Etapa A - Confira as duas capinhas pretas (`ENA` e `ENB`) na Ponte H

Na placa vermelha (**L298N**), procure a fileira de pinos pequenos na parte
inferior onde está escrito `ENA`, `IN1`, `IN2`, `IN3`, `IN4`, `ENB`.

- **Deixe as duas capinhas pretas (jumpers) encaixadas sobre `ENA` e `ENB`**, exatamente como vêm de fábrica.
- **ATENÇÃO:** **nunca** ligue nenhum cabo do NodeMCU em `ENA` ou `ENB` com essas capinhas colocadas - isso encostaria 5V direto no NodeMCU e pode queimar a placa!

### Etapa B - Ligue os 4 cabos de controle (NodeMCU → Ponte H L298N)

Pegue **4 cabos jumper fêmea-fêmea**. Olhe as letras brancas impressas ao lado
dos pinos no NodeMCU (`D1`, `D2`, `D5`, `D6`) e encaixe cada cabo na entrada
correspondente da Ponte H (`IN1`, `IN2`, `IN3`, `IN4`):

| Pino no NodeMCU | GPIO | Conectar na Ponte H L298N | Cor no diagrama | O que controla |
|---|---|---|---|---|
| **D1** | GPIO5 | **`IN1`** | Amarelo | Sentido dos 2 motores do **lado esquerdo** |
| **D2** | GPIO4 | **`IN2`** | Verde | Sentido dos 2 motores do **lado esquerdo** |
| **D5** | GPIO14 | **`IN3`** | Rosa / Magenta | Sentido dos 2 motores do **lado direito** |
| **D6** | GPIO12 | **`IN4`** | Azul | Sentido dos 2 motores do **lado direito** |

### Etapa C - Ligue os 4 motores nos bornes azuis laterais da Ponte H

A Ponte H vermelha tem **dois pares de caixinhas azuis com parafusos (bornes)**
nas laterais - um par para cada lado do carrinho:

| Canal no L298N | Onde fica | O que ligar dentro dos parafusos |
|---|---|---|
| **`OUT1` e `OUT2`** (Canal A) | Lateral esquerda | Os **2 motores do lado esquerdo juntos** (dianteiro esquerdo + traseiro esquerdo em paralelo) |
| **`OUT3` e `OUT4`** (Canal B) | Lateral direita | Os **2 motores do lado direito juntos** (dianteiro direito + traseiro direito em paralelo) |

**Como conectar em paralelo (bem simples):**
1. Pegue os **2 motores do lado esquerdo**. Cada motor tem 2 fios (um de cima e um de baixo).
2. Junte o fio de cima do motor dianteiro esquerdo com o fio de cima do motor traseiro esquerdo, torça as pontas metálicas juntas, enfie no borne **`OUT1`** e aperte o parafuso.
3. Junte os outros dois fios (de baixo) dos dois motores esquerdos, enfie no borne **`OUT2`** e aperte o parafuso.
4. Repita exatamente a mesma lógica para os **2 motores do lado direito** nos bornes **`OUT3`** e **`OUT4`**.

> **Não tenha medo de errar a cor/lado dos fios dos motores!** Se no teste
> alguma roda girar para trás quando você apertar a seta para frente (**▲**),
> nada queima - basta soltar os dois fios daquele motor específico e trocar um
> de lugar com o outro no borne.

### Etapa D - Alimentação elétrica (escolha uma das 2 montagens)

Abaixo você encontra **os dois diagramas oficiais de ligação**. Escolha a opção
que corresponde às baterias que você tem em mãos:

---

#### Opção 1 - Como montamos neste projeto (Bateria 9V + Power Bank 5V)

Esta foi a solução adotada no nosso protótipo utilizando materiais fáceis de
encontrar (**uma bateria 9V** apenas para a força dos motores e **um power bank
5V** apenas para o cérebro NodeMCU):

![Diagrama elétrico com duas fontes: Bateria 9V na Ponte H L298N e Power Bank 5V no NodeMCU ESP8266](recursos/diagrama-duas-fontes.png)

**Passo a passo desta ligação:**
1. **Bateria 9V → Ponte H L298N** (nos 3 bornes azuis da parte de baixo, escritos `12V`, `GND` e `5V`):
   - Encaixe o **fio vermelho (`+`)** da bateria 9V no borne **`12V`** e aperte o parafuso.
   - Encaixe o **fio preto (`-`)** da bateria 9V no borne **`GND`** *(espere para apertar junto com o passo 3)*.
   - **Deixe o borne `5V` do L298N completamente vazio!**
2. **Power Bank 5V → NodeMCU ESP8266:**
   - Conecte o cabo micro-USB do **power bank** na entrada USB do NodeMCU *(faça isso só na hora de ligar!)*.
3. **GND Comum (OBRIGATÓRIO - não pule este passo!):**
   - Pegue **1 cabo jumper macho-fêmea** (preto no diagrama).
   - Encaixe a ponta fêmea em qualquer pino escrito **`GND`** no NodeMCU.
   - Encaixe a ponta macho (pino metálico) no **mesmo borne `GND`** da Ponte H L298N (junto com o fio preto da bateria 9V) e aperte bem o parafuso.
   - **ATENÇÃO:** **nunca** encoste ou interligue os fios positivos (`+`) das duas fontes! Apenas o `GND` é compartilhado.

> **Por que não ligamos tudo só na bateria 9V quadrada?**  
> Baterias quadradas de 9V (6F22) foram feitas para aparelhos fracos (como
> controles ou multímetros) e não conseguem fornecer corrente alta. Quando os 4
> motores arrancam juntos, eles puxam picos acima de **1 A**, fazendo a tensão
> da bateria 9V cair bruscamente. Se o NodeMCU estiver na mesma bateria 9V, ele
> perde energia por uma fração de segundo, reinicia sozinho (*brownout*) e **o
> Wi-Fi cai toda hora**. Separar o NodeMCU no power bank elimina o problema!

---

#### Opção 2 - Montagem ideal com fonte única (2× 18650, Li-Po 2S ou 6× AA)

Se você puder comprar ou já tiver baterias recarregáveis de maior capacidade, o
**cenário ideal** em robótica móvel é alimentar **todo o carrinho com uma única
fonte** (menos peso, menos fios e apenas uma bateria para recarregar):

![Diagrama elétrico ideal com fonte única: 2 baterias 18650 alimentando a Ponte H L298N e o NodeMCU ESP8266](recursos/diagrama-fonte-unica.png)

**Baterias recomendadas para fonte única:**
- **Bateria Li-Po 2S (2 células de 3,7 V em série - 7,4 V nominal):** muito leve, compacta e com altíssima capacidade de corrente. Descontando a queda interna de ~2 V da Ponte H L298N, entrega cerca de **5,4 V** aos motores (faixa ideal para motores de 3V–6V). *Atenção: exige carregador balanceado 2S e proteção contra descarga profunda (BMS ou alarme sonoro Li-Po) para não baixar de ~6,4 V.*
- **2× baterias de lítio 18650 em série (7,4 V)** com suporte próprio *(como ilustrado no diagrama acima)* - mesma faixa de tensão da Li-Po 2S e muito fáceis de trocar e recarregar.
- **Pack de 6 pilhas AA recarregáveis (7,2 V)**.

**Passo a passo desta ligação (conforme o diagrama):**
1. Ligue o **fio vermelho (`+`)** do pack de baterias no borne **`12V`** do L298N.
2. Ligue o **fio preto (`-`)** do pack de baterias no borne **`GND`** do L298N.
3. Ligue o **`GND`** do NodeMCU no mesmo borne **`GND`** do L298N (fio preto).
4. Alimente o pino **`Vin`** do NodeMCU com **5 V** (no diagrama, saindo do borne **`5V`** do L298N).

> **Dica de estabilidade para fonte única (7,2 V – 7,4 V):** o regulador interno
> `78M05` que gera a saída `5V` no módulo L298N precisa de pelo menos ~7,2 V na
> entrada para funcionar bem. Quando a bateria começar a descarregar, essa saída
> pode ficar instável. Para máxima confiabilidade, recomenda-se usar um
> **conversor *step-down* (buck) de 5 V** dedicado (como Mini-360 ou LM2596)
> ligado direto na bateria para alimentar o NodeMCU.

---

### Checklist rápido antes de ligar a energia (30 segundos)

Antes de encaixar a bateria e o power bank, dê uma última olhada:

- [ ] Os 4 cabos de controle estão em **`D1 → IN1`**, **`D2 → IN2`**, **`D5 → IN3`**, **`D6 → IN4`**?
- [ ] As duas capinhas pretas **`ENA` e `ENB`** continuam colocadas (e **sem nenhum fio** ligado nelas)?
- [ ] O cabo de **`GND` comum** está ligando o `GND` do NodeMCU ao borne `GND` da Ponte H?
- [ ] Os fios vermelhos (`+`) das baterias estão bem firmes no borne **`12V`** (sem nenhum fiozinho solto encostando no borne do lado)?
- [ ] Na Opção 1 (duas fontes), o borne **`5V`** da Ponte H está **vazio**?

Tudo certo? Agora pode ligar!

---

## 7. Passo 5 - Ligar e pilotar pelo celular

1. **Ligue a energia:** encaixe a bateria 9V na Ponte H (um LED vermelho deve acender na placa L298N) e conecte o power bank no NodeMCU (um LED azul pisca rapidamente ao ligar).
   - *Nota:* nenhum motor deve girar sozinho ao ligar o carrinho.
2. **Conecte no Wi-Fi do carrinho:** no seu celular, abra **Configurações → Wi-Fi** e conecte na rede:

   | Campo | Valor |
   |---|---|
   | **Nome da rede (SSID)** | `Carrinho_4WD` |
   | **Senha** | `12345678` |

3. **Aviso de "Sem internet":** como o carrinho não tem internet, o Android ou iPhone pode perguntar *"Esta rede Wi-Fi não tem acesso à internet. Deseja manter a conexão?"*. **Toque em "Manter conectado"** (ou desative os **Dados Móveis / 4G / 5G** temporariamente).
4. **Abra o controle no navegador:** abra o Chrome, Safari ou outro navegador e digite exatamente na barra de endereço:

   ```
   http://192.168.4.1
   ```
   *(Você também pode tentar `http://carrinho.local`, se seu aparelho suportar mDNS.)*

5. **Confira o status:** o pontinho no topo da página deve ficar **verde ("Conectado")**.
6. **Faça o primeiro teste com o carrinho suspenso** (com as rodas fora do chão):
   - **Segure ▲ (Frente):** confira se as **4 rodas** giram para frente. Se alguma roda girar para trás, solte a seta, desligue a bateria e inverta os dois fios daquele motor no borne azul (`OUT1/OUT2` ou `OUT3/OUT4`).
   - **Solte o dedo:** as rodas devem parar na hora!

### Como funcionam os controles

```
          ▲  frente
          │
   ◄ ─────┼───── ►   esquerda / direita = gira no próprio eixo
          │
          ▼  trás
```

| Ação na tela | O que o carrinho faz |
|---|---|
| **Segurar ▲** | Anda para frente (os dois lados giram para frente) |
| **Segurar ▼** | Dá ré (os dois lados giram para trás) |
| **Segurar ◄** | Gira para a esquerda no próprio eixo (lado esquerdo de ré, direito para frente) |
| **Segurar ►** | Gira para a direita no próprio eixo (lado esquerdo para frente, direito de ré) |
| **Soltar o dedo** | Para imediatamente |

> **Segurança automática (*Failsafe*):** enquanto você mantém uma seta
> pressionada, o navegador avisa o carrinho **a cada 250 ms** que você ainda
> está segurando. Se o Wi-Fi cair, você fechar o navegador ou o celular travar,
> o carrinho percebe a falta de sinal e **para sozinho em 0,6 segundo
> (`600 ms`)** - evitando que saia andando sem controle.

---

## 8. Solução de problemas (FAQ)

| Problema | Causa mais comum e como resolver |
|---|---|
| **A porta (`COM` / `ttyUSB`) não aparece na Arduino IDE** | 1) Seu cabo micro-USB pode ser só de energia - teste outro cabo que transfira dados. 2) Instale o driver USB do chip da placa (`CP2102` ou `CH340`) e reabra a Arduino IDE. |
| **A rede `Carrinho_4WD` não aparece no celular** | Confira se o NodeMCU está ligado (LED da placa) e se o código realmente terminou de ser gravado em 100% no Passo 3. |
| **Conecto no Wi-Fi, mas `192.168.4.1` não abre** | 1) Desative os **Dados Móveis (4G/5G)** do celular durante o uso (o celular tenta abrir a página pelo 4G quando percebe que o Wi-Fi está sem internet). 2) Confira se digitou **`http://192.168.4.1`** (com `http`, **não** `https`). |
| **A página abre, mas nenhum motor se mexe** | Confira se: 1) a bateria 9V está ligada e o LED vermelho do L298N acende; 2) o cabo de **`GND` comum** entre NodeMCU e L298N está conectado; 3) as capinhas **`ENA` e `ENB`** estão colocadas. |
| **Um motor gira ao contrário quando aperto ▲** | Desligue a bateria e **inverta os dois fios daquele motor específico** no borne azul do L298N. Não precisa alterar o código. |
| **Um lado inteiro do carrinho não anda** | Confira os dois cabos jumper daquele lado (`D1`/`D2` para a esquerda ou `D5`/`D6` para a direita), a capinha (`ENA` ou `ENB`) e o aperto dos parafusos nos bornes `OUT`. |
| **O Wi-Fi cai toda vez que aperto uma seta** | Queda de tensão na alimentação (*brownout*). Certifique-se de que o NodeMCU **não** está compartilhando uma única bateria 9V quadrada com os motores (use o power bank separado da Opção 1 ou bateria de alta corrente da Opção 2). |
| **Motores fracos ou andando devagar** | Bateria 9V descarregando - troque por uma bateria nova ou migre para a Opção 2 (2× 18650, Li-Po 2S ou 6× AA recarregáveis). |
| **O carrinho para sozinho depois de ~0,6 s** | Comportamento normal de segurança (*failsafe*) quando o navegador deixa de enviar comandos contínuos. |

---

## Referência técnica

Esta seção reúne detalhes internos do projeto para professores, estudantes
curiosos e desenvolvedores que queiram modificar ou estudar o firmware.

### Pinos seguros e pinos que NÃO devem ser usados no NodeMCU

O projeto usa exclusivamente `D1 (GPIO5)`, `D2 (GPIO4)`, `D5 (GPIO14)` e
`D6 (GPIO12)` porque eles não interferem na inicialização do ESP8266 e garantem
que os motores fiquem parados no boot.

| Pino no NodeMCU | Por que evitar neste projeto |
|---|---|
| `GPIO6`–`GPIO11` | Ligados à memória flash interna - uso trava a placa imediatamente |
| **TX** (GPIO1) / **RX** (GPIO3) | Ocupados pela Serial de debug e gravação USB |
| **A0** (ADC0) | Somente entrada analógica - não atua como saída digital |
| **D3** (GPIO0) / **D4** (GPIO2) / **D8** (GPIO15) | Pinos de *strapping* de boot (nível incorreto impede a placa de iniciar) |

### Comandos HTTP (API local)

Todas as rotas respondem a requisições `GET` simples - podem ser testadas
diretamente no navegador (ex.: `http://192.168.4.1/ping`) ou via linha de
comando:

| Rota | Efeito | Resposta |
|---|---|---|
| `/` | Interface web de controle (servida da Flash / `PROGMEM`) | HTML |
| `/frente` | Anda para frente | `OK` |
| `/tras` | Ré | `OK` |
| `/esquerda` | Gira à esquerda | `OK` |
| `/direita` | Gira à direita | `OK` |
| `/parar` | Para os motores e desarma o failsafe | `OK` |
| `/ping` | Verificação de conexão (*keep-alive* da interface) | `pong` |

Exemplo opcional com `curl` (conectado na rede `Carrinho_4WD`):

```bash
curl http://192.168.4.1/ping
curl http://192.168.4.1/frente
curl http://192.168.4.1/parar
```

### Estrutura do repositório

O firmware é modularizado em 5 arquivos enxutos, cada um com uma única
responsabilidade:

| Arquivo / Pasta | Responsabilidade |
|---|---|
| [`4wd.ino`](4wd.ino) | `setup()` e `loop()` (inclui o monitoramento do failsafe de 600 ms) |
| [`config.h`](config.h) | Pinagem (`D + GPIO`), credenciais Wi-Fi, constantes e macro de log `dbg()` |
| [`motores.h`](motores.h) | Tabela única `COMANDOS[]`, `mover()`, `parar()` e `iniciarMotores()` |
| [`rotas.h`](rotas.h) | Registro das rotas HTTP a partir da tabela `COMANDOS[]` |
| [`web.h`](web.h) | Interface HTML/CSS/JS completa armazenada em `PROGMEM` |
| [`recursos/`](recursos/) | Moldes `.svg` de corte a laser do chassi/espaçadores, diagramas elétricos `.png` e vídeo da montagem física ([`montagem-fisica.mp4`](recursos/montagem-fisica.mp4)) |

> **Para entender como o carrinho anda, leia [`motores.h`](motores.h) inteiro**
> - são ~64 linhas com toda a lógica de movimento.

### Ajustes rápidos (`config.h`)

| Quero... | Constante em `config.h` |
|---|---|
| Mudar nome ou senha do Wi-Fi | `WIFI_SSID`, `WIFI_SENHA` |
| Mudar o endereço `.local` (mDNS) | `MDNS_NOME` |
| Mudar o tempo do failsafe | `TIMEOUT_MS` (padrão `600` - mantenha bem acima dos `250 ms` do heartbeat em `web.h`) |
| Desligar os logs seriais (economiza flash) | `#define DEBUG 0` |

### Monitor Serial (depuração)

Com o NodeMCU conectado via USB, abra **Ferramentas → Monitor Serial** na
Arduino IDE em **115200 baud**. Você verá os eventos em tempo real:

```
[WiFi] SSID: Carrinho_4WD
[WiFi] IP:   192.168.4.1
[mDNS] carrinho.local ativo
[HTTP] Servidor iniciado
[MOTOR] FRENTE     Esq: +1  Dir: +1
[FAILSAFE] Timeout de comando acionado
```

### Uso de memória (ESP8266 Core 3.1.2 / NodeMCU 1.0)

| Segmento | Uso | Limite |
|---|---|---|
| RAM (globais) | 29 212 B | 80 192 B (36%) |
| Flash | 301 088 B | 1 048 576 B (28%) |
| IRAM | 61 659 B | 65 536 B (94%) |

A interface HTML fica em **`PROGMEM`** (memória Flash), não na RAM - por isso a
RAM permanece em ~36%.

### Documentação oficial e materiais de estudo

- **Espressif Systems:** [ESP8266EX Datasheet](https://www.espressif.com/sites/default/files/documentation/esp8266ex_datasheet_en.pdf) · [ESP8266 Hardware Design Guidelines](https://www.espressif.com/sites/default/files/documentation/esp8266_hardware_design_guidelines_en.pdf)
- **NodeMCU & ESP8266 Core:** [NodeMCU DevKit v1.0](https://github.com/nodemcu/nodemcu-devkit-v1.0) · [NodeMCU Docs](https://nodemcu.readthedocs.io/) · [ESP8266 Arduino Core Docs](https://arduino-esp8266.readthedocs.io/)
- **Ponte H L298N:** [STMicroelectronics L298 Datasheet](https://www.st.com/en/motor-drivers/l298.html) · [Guia Definitivo da Ponte H L298N (Eletrogate)](https://blog.eletrogate.com/guia-definitivo-de-uso-da-ponte-h-l298n/)
- **Motores CC TT (3V–6V, 1:48):** [Especificações técnicas de referência (Adafruit)](https://www.adafruit.com/product/3777)
- **Arduino IDE 2:** [Documentação Oficial](https://docs.arduino.cc/software/ide-v2/)
- **Guias Random Nerd Tutorials (ESP8266):**
  - [Introdução à ESP8266](https://randomnerdtutorials.com/getting-started-with-esp8266-wifi-transceiver-review/)
  - [Como instalar a placa ESP8266 na Arduino IDE](https://randomnerdtutorials.com/how-to-install-esp8266-board-arduino-ide/)
  - [Referência de pinagem (quais GPIOs usar)](https://randomnerdtutorials.com/esp8266-pinout-reference-gpios/)
  - [NodeMCU ESP8266 com Motor DC e Ponte H L298N](https://randomnerdtutorials.com/esp8266-nodemcu-dc-motor-l298n-motor-driver-control-speed-direction/)
