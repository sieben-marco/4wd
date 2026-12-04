# Carrinho 4WD — controle por Wi-Fi

Carrinho robótico de 4 rodas controlado pelo celular ou computador,
sem precisar de internet. O **NodeMCU ESP8266** cria a própria rede Wi-Fi e
serve uma interface de controle no navegador.

```
┌──────────────┐      Wi-Fi (AP)       ┌──────────────┐
│  Celular /   │ ────────────────────► │  NodeMCU     │      ┌─────────────┐
│  Navegador   │   192.168.4.1         │  ESP8266     │ ───► │ Driver      │
│              │ ◄──────────────────── │              │      │ L298N/etc   │ ──► 4 motores
└──────────────┘      resposta         └──────────────┘      └─────────────┘
```

---

## Como funciona

1. O ESP8266 sobe um **ponto de acesso** chamado `Carrinho_4WD`.
2. Você conecta o celular nessa rede e abre `192.168.4.1` (ou `carrinho.local`).
3. A interface mostra uma **cruz de 4 setas** para controle do carrinho.
4. Segurando uma seta, o navegador reenvia o comando **a cada 250 ms**.
5. Se nenhum comando chegar em **600 ms**, o carrinho **para sozinho**
   (*failsafe*) — cobre Wi-Fi caindo, navegador fechando ou página travando.
6. Soltar o dedo já dispara o comando de parada.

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
- **Driver de motores** com entradas `IN1..IN4` e enables `ENA`/`ENB`
  (L298N ou equivalente — jumpers `ENA`/`ENB` mantidos **colocados**, sem fios no NodeMCU)
- **4 motores CC** de 3V-6v — 2 por lado
- Bateria / fonte para os motores
- Fios

### Pinagem

| Função | Pino | GPIO | Observação |
|---|---|---|---|
| IN1 — motor esquerdo | **D1** | GPIO5 | Pino mais seguro da placa |
| IN2 — motor esquerdo | **D2** | GPIO4 | Pino mais seguro da placa |
| IN3 — motor direito | **D5** | GPIO14 | |
| IN4 — motor direito | **D6** | GPIO12 | |

**Lado esquerdo** = IN1 + IN2 · **Lado direito** = IN3 + IN4

Pinos que **não podem** ser usados:

| Pino | Motivo |
|---|---|
| GPIO6–GPIO11 | Ligados à memória flash — uso causa crash |
| **TX** (GPIO1) / **RX** (GPIO3) | Ocupados pela Serial e pelo chip USB-serial |
| **A0** (ADC0) | Só entrada analógica — não gera PWM |
| **D0** (GPIO16) | PWM lento (escrita extra no registrador RTC) e LED onboard na NodeMCU V3 |

---

## ⚡ Precisa de resistor? (segurança elétrica)

**Não. Nenhum resistor externo é necessário neste projeto.**

| Verificação | Situação |
|---|---|
| **Corrente** | Limite do ESP8266 é **12 mA por pino**. As 4 saídas alimentam entradas TTL do L298N, que consomem **µA**. Folga de mais de 99%. |
| **Tensão HIGH** | ESP entrega **3,3 V**; o L298N precisa de **≥ 2,3 V**. Folga de 1,0 V. |
| **Tensão LOW** | ESP entrega **≈ 0,1 V**; o L298N aceita até **1,5 V**. Folga de 1,4 V. |
| **Conversão de nível** | Não é necessária — 3,3 V já é nível TTL válido. |

### De onde vem a ideia de que algum pino precisa de resistor

- **D8 (GPIO15)** — é *strapping* de boot e precisa estar LOW. A placa
  **NodeMCU já traz esse pull-down soldado** (sem ele o ESP não sobe). Então o
  resistor que se precisaria **já vem de fábrica**. ✅
- **D0 (GPIO16)** — é o único pino com pull-down **interno**, mas **não tem
  pull-up interno**. Ou seja: se você precisasse de um pull-up no D0, **aí
  sim** seria preciso um resistor externo. Nos demais pinos (0–15) o pull-up
  interno (`INPUT_PULLUP`) basta para botões.
- **D3 (GPIO0)** e **D4 (GPIO2)** — já têm pull-up externo de 10 kΩ na placa.

No nosso projeto **todos os 4 sinais são saídas** indo para entradas passivas
do driver. Não há entrada flutuando, não há limite de corrente a respeitar e
não há diferença de tensão a converter.

### ⚠️ O único risco real de curto: o jumper ENA/ENB

O módulo de L298N usa o jumper para ligar o pino `ENA`/`ENB` ao **plano de
+5V**. Como este projeto **não liga fios do ESP em `ENA`/`ENB`**, manter os
jumpers colocados é totalmente seguro (os motores ficam sempre habilitados em
100%):

| Situação | Resultado |
|---|---|
| Jumper **colocado** + *sem* fio do ESP (configuração atual) | ✅ Seguro — motores habilitados em 100% |
| Jumper **colocado** + fio do ESP no pino | ❌ **Curto: 5V na saída de 3,3V → queima o GPIO** |
| Jumper **removido** + fio do ESP no pino | ✅ Seguro (caso queira reativar PWM no futuro) |

Por isso o passo 2 do checklist abaixo existe.

### Outros cuidados de fiação

- **GND comum** entre NodeMCU e driver — sem ele nada funciona direito.
- **Nunca** deixe a tensão dos motores (7–35V) chegar num pino do ESP.
- Confira a **polaridade** da alimentação dos motores.

### Conflitos para o futuro

| Pinos em uso | Função alternativa |
|---|---|
| D5/D6 | Parte do barramento **SPI** (SCLK/MISO) — `D7` e `D8` estão livres |
| D1/D2 | **I2C padrão** — um OLED I2C conflita com IN1/IN2 |
| TX/RX | Ocupados pela Serial de debug |

---

## Como fazer funcionar

### 1. Instalar

- [Arduino IDE](https://www.arduino.cc/en/software) (v2.x)
- No IDE: **Arquivo → Preferências → URLs adicionais de Gerenciador de Placas**,
  cole:

  ```
  https://arduino.esp8266.com/stable/package_esp8266com_index.json
  ```

- **Ferramentas → Placa → Gerenciador de Placas** → instale
  **esp8266 by ESP8266 Community** (este projeto foi compilado na **3.1.2**)
- **Ferramentas → Placa → esp8266 → NodeMCU 1.0 (ESP-12E Module)**

### 2. Ligar os fios

Siga a tabela de pinagem acima. Confira:

- [ ] **Jumpers `ENA`/`ENB` colocados** no driver e **sem fios** ligados
      neles ⚠️ *Nunca ligue um fio do ESP com o jumper posto — isso
      curto-circuita 5V na saída de 3,3V e queima o GPIO.*
- [ ] **GND comum** entre NodeMCU e driver (obrigatório)
- [ ] Alimentação dos motores na fonte/bateria do driver, **não** no NodeMCU
- [ ] Nenhum fio de tensão de motor encostando em pino do ESP

> **Nenhum resistor é necessário.** Ver a seção ⚡ acima.

### 3. Gravar

Abra `4wd.ino` no Arduino IDE, selecione a placa e a porta, clique em **→**.

Via terminal (arduino-cli):

```powershell
$cli = "C:\Program Files\Arduino IDE\resources\app\lib\backend\resources\arduino-cli.exe"

# Compilar (não precisa da placa conectada)
& $cli compile --fqbn esp8266:esp8266:nodemcuv2 "C:\Users\04513901055\Documents\Arduino\4wd"

# Descobrir a porta
& $cli board list

# Gravar (substitua COMx)
& $cli upload --fqbn esp8266:esp8266:nodemcuv2 -p COMx "C:\Users\04513901055\Documents\Arduino\4wd"
```

### 4. Usar

1. No celular: **Wi-Fi → conectar em `Carrinho_4WD`**, senha `12345678`.
2. Abrir **`http://192.168.4.1`** (ou `http://carrinho.local`).
3. **Segure** uma seta para andar. **Solte** para parar.
4. O pontinho verde confirma conexão; vermelho = desconectado.

> **Dica:** no iPhone/Android, se a rede não tiver internet o sistema às vezes
> desconecta sozinho. Ative *"usar dados móveis simultaneamente"* ou conecte
> pela rede 5 GHz/2,4 GHz do celular em modo manual.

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
| Segurar ◄ | Gira à esquerda: lado esquerdo anda de ré, direito para frente |
| Segurar ► | Gira à direita |
| Soltar | Para |

---

## Comandos HTTP

Todos `GET`. Útil para testar no terminal ou integrar com outra coisa.

| Rota | Efeito | Resposta |
|---|---|---|
| `/` | Interface web | HTML |
| `/frente` | Anda para frente | `OK` |
| `/tras` | Ré | `OK` |
| `/esquerda` | Gira à esquerda | `OK` |
| `/direita` | Gira à direita | `OK` |
| `/parar` | Para e desarma o failsafe | `OK` |
| `/ping` | Keep-alive da interface | `pong` |

```powershell
Invoke-RestMethod "http://192.168.4.1/frente"
Invoke-RestMethod "http://192.168.4.1/parar"
```

---

## Estrutura do código

O projeto é dividido em 5 arquivos — cada um com uma responsabilidade:

| Arquivo | Responsabilidade |
|---|---|
| `config.h` | Pinagem, Wi-Fi, constantes e a macro de log `dbg()` |
| `motores.h` | Tabela de comandos + `mover()` + `iniciarMotores()` |
| `rotas.h` | Registro das rotas HTTP |
| `web.h` | Interface HTML/CSS/JS (`INDEX_HTML` em PROGMEM) |
| `4wd.ino` | `setup()` e `loop()` |

**Para entender como o carrinho anda, leia `motores.h` inteiro** — são ~64
linhas e toda a lógica de movimento está lá.

---

## Ajustes rápidos

Tudo o que costuma mudar está em `config.h`:

| Quero... | Onde |
|---|---|
| Mudar nome/senha do Wi-Fi | `WIFI_SSID`, `WIFI_SENHA` |
| Mudar o hostname | `MDNS_NOME` |
| Mudar o tempo do failsafe | `TIMEOUT_MS` (padrão 600) |
| Desligar os logs | `#define DEBUG 0` |

Para **remover os logs por completo** (economiza flash), troque `DEBUG` para `0`.

---

## Solução de problemas

| Sintoma | Causa provável |
|---|---|
| Não sobe do flash / entra em modo de gravação sozinho | Algo puxando **GPIO0 (D3)** para baixo — confira se nenhum fio está em D3 |
| Motores não giram apesar do log aparecer | Jumpers `ENA`/`ENB` removidos no driver (sem jumper nem PWM, o driver fica desabilitado) |
| Um lado não anda | Confira IN1/IN2 (D1/D2) ou IN3/IN4 (D5/D6); confira GND comum |
| Anda ao contrário | Inverta os fios de um dos motores **ou** inverta os sinais na tabela `COMANDOS[]` |
| Para sozinho depois de ~0,6 s | Failsafe normal: falta o heartbeat — veja se a página está aberta |
| LED vermelho "Desconectado" | Celular saiu da rede `Carrinho_4WD` |
| Carrega e reinicia ao acelerar | Fonte/bateria fraca — os motores puxam a 3,3V |

### Monitor serial

Ferramentas → Monitor Serial → **115200 baud**. Você verá:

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
ficou em 36%. Se você adicionar HTML, mantenha `PROGMEM`.
