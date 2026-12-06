# Carrinho 4WD

Carrinho robótico de 4 rodas controlado pelo celular ou computador,
sem precisar de internet. O **NodeMCU ESP8266** cria a própria rede Wi-Fi e
serve uma interface de controle direto no navegador.

```
┌──────────────┐      Wi-Fi (AP)       ┌──────────────┐
│  Celular /   │ ────────────────────► │  NodeMCU     │      ┌─────────────┐
│  Navegador   │   192.168.4.1         │  ESP8266     │ ───► │ Driver      │
│              │ ◄──────────────────── │              │      │ L298N       │ ──► 4 motores
└──────────────┘      resposta         └──────────────┘      └─────────────┘
```

---

## Como funciona

1. O ESP8266 sobe um **ponto de acesso** chamado `Carrinho_4WD`.
2. Você conecta o celular nessa rede e abre `192.168.4.1` (ou `carrinho.local`).
3. A interface exibe um **controle de setas** (frente, trás, esquerda e direita)
   para pilotar o carrinho.
4. Enquanto você segura uma seta, o navegador reenvia o comando **a cada 250 ms**.
5. Se nenhum comando chegar em **600 ms**, o carrinho **para sozinho**
   (*failsafe*) — cobre Wi-Fi caindo, navegador fechando ou página travando.
6. Soltar o dedo já envia o comando de parada imediatamente.

### Rede

| Item | Valor |
|---|---|
| SSID | `Carrinho_4WD` |
| Senha | `12345678` |
| IP | `192.168.4.1` |
| Hostname | `carrinho.local` (mDNS) |

---

## Hardware

- **NodeMCU ESP8266** (ESP-12E) — placa usada para desenvolver e testar
- **Ponte H L298N** (driver de motores) com os jumpers `ENA` e `ENB` mantidos
  **colocados** (padrão de fábrica)
- **4 motores CC** com caixa de redução (3V–6V) — 2 por lado
- **Bateria 9V** (com clip conector) para alimentar a Ponte H e os motores
- **Power bank (5V)** com cabo micro-USB para alimentar o NodeMCU ESP8266
- **Cabos jumper** (fêmea-fêmea / macho-fêmea) para prototipagem e fios
  flexíveis para os motores
- **Chassi e espaçadores** (veja os arquivos de corte a laser em `recursos/`)

### Alimentação

#### Abordagem ideal (uma única fonte)

O cenário ideal para um carrinho 4WD é alimentar **tanto a Ponte H quanto o
NodeMCU ESP8266 com uma única fonte de alta corrente** — reduzindo peso, fios e
a necessidade de carregar duas baterias diferentes:

- **Bateria Li-Po 2S (2 células de 3,7 V em série — 7,4 V nominal):** muito leve,
  compacta e com altíssima taxa de descarga. Como a Ponte H L298N tem queda
  interna de ~2 V, os 7,4 V entregam cerca de **5,4 V** aos motores — ideal para
  motores CC de 3V–6V. *(Exige carregador balanceado 2S e proteção contra
  descarga profunda via BMS ou alarme Li-Po para não cair abaixo de ~6,4 V).*
- **2 baterias de lítio 18650 em série (7,4 V)** com suporte dedicado (mesma
  faixa de tensão da Li-Po 2S, mais fáceis de trocar e recarregar).
- **Pack de 6 pilhas AA recarregáveis (7,2 V)**.

Essas fontes entregam corrente alta sem queda brusca de tensão. Para derivar os
5 V do NodeMCU a partir de uma fonte de 7,2 V–7,4 V, o mais recomendado é usar
um **conversor *step-down* (buck) de 5 V** dedicado (como Mini-360 ou LM2596),
pois o regulador linear `78M05` embutido no L298N precisa de pelo menos ~7,2 V
para manter 5 V estáveis e pode falhar quando a bateria começar a descarregar.

#### Como alimentamos neste projeto

Como montamos o projeto com uma **bateria 9V quadrada**, optamos por usar
**duas fontes separadas** ligadas pelo **GND comum**:

- **Ponte H (L298N) e motores:** alimentados pela **bateria 9V**.
- **NodeMCU ESP8266:** alimentado por um **power bank (5V)** na porta micro-USB.

#### Por que só a bateria 9V não é suficiente?

Baterias 9V quadradas (6F22) foram projetadas para cargas de baixo consumo e
não conseguem entregar correntes altas de forma estável. Quando os 4 motores CC
arrancam juntos, eles puxam picos acima de **1 A**, fazendo a tensão da bateria
9V cair bruscamente. Se o NodeMCU compartilhar essa mesma bateria (mesmo usando
a saída de 5V do L298N), a alimentação da placa despenca abaixo do mínimo de
operação, o ESP8266 sofre reinicialização por queda de tensão (*brownout*) e o
**Wi-Fi cai com frequência**. Separar o NodeMCU no power bank resolve o
problema com os componentes disponíveis.

### Pinagem

#### Sinais de controle (NodeMCU → Ponte H L298N)

| Função | Pino no NodeMCU | GPIO | Observação |
|---|---|---|---|
| `IN1` — lado esquerdo | **D1** | GPIO5 | Pino seguro (LOW durante todo o boot) |
| `IN2` — lado esquerdo | **D2** | GPIO4 | Pino seguro (LOW durante todo o boot) |
| `IN3` — lado direito | **D5** | GPIO14 | |
| `IN4` — lado direito | **D6** | GPIO12 | |

**Lado esquerdo** = `IN1` + `IN2` · **Lado direito** = `IN3` + `IN4`

#### Ordem dos bornes dos motores no L298N

A ponte H L298N possui **2 canais de saída** nos bornes azuis laterais, um para
cada lado do carrinho:

| Canal no L298N | Controlado por | O que ligar |
|---|---|---|
| **`OUT1` e `OUT2`** (Canal A — lado esquerdo) | `IN1` e `IN2` (`D1` e `D2`) | Os **2 motores do lado esquerdo em paralelo** (dianteiro esquerdo + traseiro esquerdo) |
| **`OUT3` e `OUT4`** (Canal B — lado direito) | `IN3` e `IN4` (`D5` e `D6`) | Os **2 motores do lado direito em paralelo** (dianteiro direito + traseiro direito) |

- **Ligação em paralelo por lado:** junte os dois fios correspondentes dos
  motores do mesmo lado no mesmo par de bornes (`OUT1`/`OUT2` para a esquerda e
  `OUT3`/`OUT4` para a direita), para que as duas rodas de cada lado girem
  sempre juntas.
- **Sentido de giro (polaridade):** como os motores ficam montados espelhados
  no chassi, é comum algum motor girar ao contrário no primeiro teste. Se uma
  roda girar para trás quando você segurar **▲**, basta **inverter os dois fios
  daquele motor específico** no borne do L298N — não é necessário alterar o
  código.

#### Pinos que não devem ser usados no NodeMCU

| Pino | Motivo |
|---|---|
| `GPIO6`–`GPIO11` | Ligados à memória flash interna — uso trava a placa |
| **TX** (GPIO1) / **RX** (GPIO3) | Usados pela Serial de debug e gravação USB |
| **A0** (ADC0) | Somente entrada analógica — não atua como saída digital |
| **D3** (GPIO0) / **D4** (GPIO2) / **D8** (GPIO15) | Pinos de *strapping* de boot (podem impedir a inicialização) |

---

## Chassi e corte a laser

A pasta [`recursos/`](recursos/) contém os desenhos vetoriais em **SVG** prontos
para **corte a laser** (em MDF, acrílico ou similar):

| Arquivo | Descrição |
|---|---|
| [`recursos/4wd-chassi.svg`](recursos/4wd-chassi.svg) | Base do chassi 4WD com furações e encaixes (180 × 280 mm) |
| [`recursos/4wd-espaçador.svg`](recursos/4wd-espaçador.svg) | Espaçadores para montagem da estrutura |

---

## Como fazer funcionar

### 1. Instalar

- Instale o [Arduino IDE](https://www.arduino.cc/en/software) (v2.x).
- No IDE, abra **Arquivo → Preferências → URLs adicionais de Gerenciador de Placas** e cole:

  ```
  https://arduino.esp8266.com/stable/package_esp8266com_index.json
  ```

- Vá em **Ferramentas → Placa → Gerenciador de Placas** e instale
  **esp8266 by ESP8266 Community** *(compilado na versão 3.1.2)*.
- Selecione **Ferramentas → Placa → esp8266 → NodeMCU 1.0 (ESP-12E Module)**.

### 2. Ligar os fios

Faça a montagem elétrica seguindo estes 4 passos (com as baterias desligadas):

1. **Sinais de controle (4 cabos jumper entre NodeMCU e L298N):**
   - `D1` → `IN1`
   - `D2` → `IN2`
   - `D5` → `IN3`
   - `D6` → `IN4`
   - Confira se os jumpers `ENA` e `ENB` continuam **colocados** no L298N.

2. **Motores nos bornes laterais do L298N:**
   - Ligue os **2 motores do lado esquerdo** em paralelo nos bornes **`OUT1` e `OUT2`**.
   - Ligue os **2 motores do lado direito** em paralelo nos bornes **`OUT3` e `OUT4`**.

3. **Alimentação separada:**
   - **Bateria 9V → L298N:** fio vermelho (`+`) no borne **`12V`** e fio preto (`-`) no borne **`GND`**. Deixe o borne **`5V`** do L298N vazio.
   - **Power bank → NodeMCU:** conecte normalmente pela porta **micro-USB** do NodeMCU.

4. **GND comum (obrigatório):**
   - Ligue **1 cabo jumper** de qualquer pino **`GND`** do NodeMCU até o mesmo borne **`GND`** do L298N (junto com o fio preto da bateria 9V).
   - **Nunca** interligue os polos positivos (`+`) das duas fontes.

```
   [Power Bank 5V]                                   [Bateria 9V]
    (micro-USB)                                     (+)        (-)
         │                                           │          │
         ▼                                           ▼          ▼
┌─────────────────────┐                         ┌────────────────────────┐
│   NodeMCU ESP8266   │                         │     Ponte H L298N      │
│                     │  D1, D2, D5, D6         │                        │
│  IN1..IN4 (4 cabos) ├────────────────────────►│ IN1, IN2, IN3, IN4     │
│                     │                         │                        │
│                 GND ├─────────────────────────┤ GND   (Borne 5V vazio) │
└─────────────────────┘     GND comum (0V)      └────────────────────────┘
```

### 3. Gravar

1. Conecte o NodeMCU ao computador via cabo USB (de dados).
2. Abra o arquivo `4wd.ino` na **Arduino IDE** (os arquivos `.h` da pasta são carregados automaticamente em abas).
3. Em **Ferramentas**, confirme:
   - **Placa:** `NodeMCU 1.0 (ESP-12E Module)`
   - **Porta:** a porta serial correspondente ao seu NodeMCU
4. Clique no botão **Carregar (→)** para compilar e gravar o código na placa.

### 4. Usar

1. Ligue a bateria 9V da Ponte H e conecte o power bank no NodeMCU.
2. No celular: **Wi-Fi → conectar em `Carrinho_4WD`**, senha `12345678`.
3. Abra o navegador e acesse **`http://192.168.4.1`** (ou `http://carrinho.local`).
4. **Segure** uma seta para movimentar o carrinho e **solte** para parar.
5. O pontinho verde confirma conexão ativa; vermelho indica desconectado.

> **Dica:** no Android e iOS, como a rede não tem acesso à internet, o sistema
> pode tentar voltar para os dados móveis sozinho. Quando aparecer o aviso,
> escolha *"Manter conectado"* ou desative os dados móveis temporariamente.

---

## Controles

```
          ▲  frente
          │
   ◄ ─────┼───── ►   esquerda / direita = gira no próprio eixo
          │
          ▼  trás
```

| Ação | Resultado |
|---|---|
| Segurar ▲ | Anda para frente (ambos os lados) |
| Segurar ▼ | Ré |
| Segurar ◄ | Gira à esquerda (lado esquerdo de ré, direito para frente) |
| Segurar ► | Gira à direita (lado esquerdo para frente, direito de ré) |
| Soltar | Para imediatamente |

---

## Comandos HTTP

Todas as rotas respondem a requisições `GET` simples — você pode testá-las
diretamente na barra de endereços do navegador (por exemplo, abrindo
`http://192.168.4.1/ping`) ou integrá-las a qualquer cliente HTTP.

| Rota | Efeito | Resposta |
|---|---|---|
| `/` | Interface web de controle | HTML |
| `/frente` | Anda para frente | `OK` |
| `/tras` | Ré | `OK` |
| `/esquerda` | Gira à esquerda | `OK` |
| `/direita` | Gira à direita | `OK` |
| `/parar` | Para e desarma o failsafe | `OK` |
| `/ping` | Verificação de conexão (*keep-alive*) | `pong` |

Exemplo opcional com `curl` (Linux, macOS ou Windows):

```bash
curl http://192.168.4.1/ping
curl http://192.168.4.1/frente
curl http://192.168.4.1/parar
```

---

## Estrutura do projeto

O firmware é dividido em 5 arquivos — cada um com uma responsabilidade:

| Arquivo / Pasta | Responsabilidade |
|---|---|
| `4wd.ino` | `setup()` e `loop()` (inclui a checagem do failsafe) |
| `config.h` | Pinagem, Wi-Fi, constantes e a macro de log `dbg()` |
| `motores.h` | Tabela de comandos + `mover()` + `iniciarMotores()` |
| `rotas.h` | Registro das rotas HTTP |
| `web.h` | Interface HTML/CSS/JS (`INDEX_HTML` em `PROGMEM`) |
| `recursos/` | Arquivos `.svg` do chassi e espaçadores para corte a laser |

**Para entender como o carrinho anda, leia `motores.h` inteiro** — são ~64
linhas com toda a lógica de movimento.

---

## Ajustes rápidos

Tudo o que costuma mudar está em `config.h`:

| Quero... | Onde |
|---|---|
| Mudar nome/senha do Wi-Fi | `WIFI_SSID`, `WIFI_SENHA` |
| Mudar o hostname | `MDNS_NOME` |
| Mudar o tempo do failsafe | `TIMEOUT_MS` (padrão `600`) |
| Desligar os logs seriais | `#define DEBUG 0` |

Para **remover os logs por completo** (economiza flash), troque `DEBUG` para `0`.

---

## Solução de problemas

| Sintoma | Causa provável e solução |
|---|---|
| Um motor gira ao contrário ao apertar ▲ | Inverta os dois fios daquele motor específico no borne do L298N |
| Um lado inteiro não anda | Confira os cabos jumper (`D1`/`D2` ou `D5`/`D6`), os jumpers `ENA`/`ENB` colocados no L298N e o cabo de **GND comum** |
| Motores fracos ou carrinho sem força | Bateria 9V descarregando — troque a bateria ou faça upgrade para 2× 18650 / pilhas AA |
| Celular desconecta do Wi-Fi sozinho | Rede sem internet — confirme *"Manter conectado"* no celular ou desative os dados móveis durante o uso |
| Carrinho para sozinho depois de ~0,6 s | Comportamento normal do *failsafe* quando o navegador deixa de enviar comandos contínuos |

### Monitor serial

Na Arduino IDE: **Ferramentas → Monitor Serial → 115200 baud**. Você verá:

```
[WiFi] SSID: Carrinho_4WD
[WiFi] IP:   192.168.4.1
[mDNS] carrinho.local ativo
[HTTP] Servidor iniciado
[MOTOR] FRENTE     Esq: +1  Dir: +1
[FAILSAFE] Timeout de comando acionado
```

---

## Memória (compilado na 3.1.2 / NodeMCU 1.0)

| Segmento | Uso | Limite |
|---|---|---|
| RAM (globais) | 29 212 B | 80 192 B (36%) |
| Flash | 301 088 B | 1 048 576 B (28%) |
| IRAM | 61 659 B | 65 536 B (94%) |

A interface HTML fica em **PROGMEM** (flash), não na RAM — por isso a RAM
fica em ~36%. Se você adicionar HTML, mantenha `PROGMEM`.
