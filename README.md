<div align="center">

<img src="docs/screenshots/main-menu.webp" alt="Alchemix — the magical potion shop" width="100%">

# 🔮 A L C H E M I X

*Mix wisely. Magic has consequences.* 

[About](#-project-description) · [Architecture](#-architecture-overview) · [Gameplay](#-game-rules) · [OOP Principles](#-object-oriented-programming-principles) · [Build & Run](#-build--run)

</div>

---

## 📖 Project Description

**Alchemix** is a fantasy potion shop management game developed in C++ using the Qt Widgets framework. The player takes the role of an alchemist, carefully choosing ingredients to answer the requests of villagers and witches while managing available resources, gold and reputation.

Players consult an interactive recipe book, combine three distinct ingredients in a cauldron and receive feedback based on the potion's accuracy. The two customer types introduce a strategic dilemma: helping villagers builds trust, while fulfilling malicious requests may earn more gold at the cost of the shop's reputation.

The project demonstrates object-oriented software design through a modular game architecture, polymorphic customer behavior, custom exceptions, automated tests and an event-driven graphical interface.

<div align="center">

| **12** | **14** | **14** | **2** |
| :---: | :---: | :---: | :---: |
| Ingredients | Characters | Request types | Game modes |

</div>

---

## 🛠️ Technologies Used

- **C++11** — core game logic and object-oriented programming.
- **Qt 5.15 / Qt Widgets** — graphical interface, event handling and custom widgets.
- **Qt Designer** — main window and dialog layouts.
- **QSS & Qt Resource System** — visual themes, images, sprite atlases and bundled application resources.
- **CMake & CTest** — build configuration and automated test execution.
- **Git & GitHub** — collaborative development and version control.

---

## 🧱 Architecture Overview

The application separates **game management**, **domain models**, **graphical presentation**, and **exception handling**. The `GameManager` acts as the central controller, allowing the graphical interface to interact with the game through its public methods instead of implementing gameplay rules directly.

### UML Class Diagram

<div align="center">
  <a href="docs/uml/Alchemix_UML.webp">
    <img src="docs/uml/Alchemix_UML.webp" alt="Alchemix UML class diagram — architecture overview" width="100%">
  </a>
  <p><em>Class relationships, inheritance, composition and dependencies.</em></p>
</div>

[View the detailed UML class diagram](docs/uml/Alchemix_DetailedUML.webp) — includes additional attributes and operations.

### 🔹 Core Model Classes

| Class | Responsibility |
| :--- | :--- |
| `Ingredient` | Represents an ingredient with its name, ID, cost and properties. |
| `Inventory` | Tracks the player's stock and handles adding or consuming ingredients. |
| `Shop` | Manages the merchant's ingredient catalog, stock and purchases. |
| `Potion` | Holds the three selected ingredients and validates the mixture. |
| `PotionRequest` | Defines a customer's desired effect, ingredient weights and accuracy calculation. |
| `PotionBook` | Provides the ingredient catalog, requests and suitable remedies. |

### 🔹 Customer System

- **`Customer`** — abstract base class that defines common customer information and virtual operations for rewards, reputation changes and reactions.
- **`Villager`** — implements healing requests and reputation-based rewards.
- **`Witch`** — implements the economic and reputation consequences of malicious requests.
- **`CustomerFactory`** — generates shuffled daily customer queues and matches characters to request templates.

### 🔹 Game Management

- **`GameManager`** — coordinates customer progression, potion preparation, stock, purchases, gold, reputation and victory or defeat.
- **`CampaignRules`** — central namespace containing daily customer quotas, witch quotas and campaign ending conditions.

### 🔹 Graphical Interface & Exceptions

`MainWindow`, `RecipeBookDialog`, `ShopDialog`, `GameOverDialog` and `MagicHomePage` represent the presentation layer. The `UiArt` namespace provides reusable visual helpers.

`GameException` serves as the base of the custom exception hierarchy, which includes **InvalidPotionException**, **InsufficientGoldException**, and **OutOfStockException**.

---

## 🖥️ User Interface

The interface is built using **Qt Widgets** and custom fantasy-themed artwork. Each screen presents the relevant game state through Qt signals and slots.

### Customer Interactions

<table>
  <tr>
    <td align="center" width="50%"><a href="docs/screenshots/villager-request.webp"><img src="docs/screenshots/villager-request.webp" alt="A villager requesting a healing potion" width="100%"></a><br><b>Villager Request</b><br>Read the request, check the recipe book and choose ingredients.</td>
    <td align="center" width="50%"><a href="docs/screenshots/witch-request.webp"><img src="docs/screenshots/witch-request.webp" alt="A witch requesting a malicious potion" width="100%"></a><br><b>Witch Request</b><br>Balance profitable requests against the cost to reputation.</td>
  </tr>
</table>

### Brewing & Feedback

<div align="center">
  <a href="docs/screenshots/potion-success.webp"><img src="docs/screenshots/potion-success.webp" alt="Successful potion with an accuracy bar, gold reward and reputation change" width="100%"></a>
  <p><em>Successful potion — accuracy, gold and reputation feedback appear in the customer panel.</em></p>
</div>

### Daily Progress & Merchant

<table>
  <tr>
    <td align="center" width="50%"><a href="docs/screenshots/day-summary.webp"><img src="docs/screenshots/day-summary.webp" alt="Daily summary showing gold earned and reputation" width="100%"></a><br><b>Day Summary</b><br>Review the results and choose the next step.</td>
    <td align="center" width="50%"><a href="docs/screenshots/merchant-shop.webp"><img src="docs/screenshots/merchant-shop.webp" alt="Merchant's shop with ingredient stock, prices and quantities" width="100%"></a><br><b>Merchant’s Shop</b><br>Restock supplies between workdays.</td>
  </tr>
</table>

### Game Results

<table>
  <tr>
    <td align="center" width="50%"><a href="docs/screenshots/victory.webp"><img src="docs/screenshots/victory.webp" alt="Victory dialog after completing the demo campaign" width="100%"></a><br><b>Victory</b><br>Complete the final day while protecting the shop’s reputation.</td>
    <td align="center" width="50%"><a href="docs/screenshots/game-over.webp"><img src="docs/screenshots/game-over.webp" alt="Game over dialog after reputation drops below the minimum" width="100%"></a><br><b>Game Over</b><br>Start a new game or exit when the reputation threshold is no longer met.</td>
  </tr>
</table>

The graphical interface includes:

- An animated home screen with **Play**, **Demo Mode** and **How to Play**.
- Customer portraits, dialogue and outcome feedback.
- Ingredient shelves and three clickable preparation slots.
- An interactive, open recipe book with ingredient and request pages.
- A gold counter, reputation bar and day/customer indicators.
- A themed merchant interface for purchasing supplies between days.
- Daily summaries, victory and game-over dialogs.

### ✨ MagicHomePage

`MagicHomePage` is a custom Qt widget that paints an illustrated background and animates glowing particles using a timer. This component demonstrates inheritance from `QWidget` and overriding Qt paint and visibility events.

---

## 🎮 Game Rules

### Campaign Modes

| Day | Normal customers | Witches | Demo customers |
| :---: | :---: | :---: | :---: |
| 1 | 2 | 1 | 2 |
| 2 | 4 | 1 | 4 · **Final** |
| 3 | 5 | 2 | — |
| 4 | 6 | 2 | — |
| 5 | 8 · **Final** | 3 | — |
| **Total** | **25** | **9** | **6** |

Both modes begin with **0 gold**, **100% reputation** and an initial inventory. Demo Mode uses the same game mechanics with a two-day campaign.

### Potion Preparation

1. Read the customer's request and consult the recipe book.
2. Select exactly three different ingredients from the available stock.
3. Click **Mix** to brew and serve the potion, or choose **Refuse request**.
4. Review the accuracy, gold earned and reputation change before advancing.

Ingredients have positive, neutral or negative weights for each request. The potion's accuracy is calculated as follows:

```text
Potency  = sum of the selected ingredient weights
Accuracy = clamp(100 × Potency / Required Potency, 0, 100)
Success  = Accuracy ≥ 70%
```

### Gold & Reputation

| Customer outcome | Gold reward | Reputation |
| :--- | :--- | :---: |
| Successful villager potion | Beneficial ingredient cost × 1.2 | +10 |
| Failed villager potion | Beneficial ingredient cost × 1.2 | −10 |
| Villager refused | 0 | −15 |
| Successful malicious witch potion | Beneficial ingredient cost × 1.8 | −15 |
| Failed witch potion | 0 | −5 |
| Witch refused | 0 | +15 |

Gold rewards are rounded to the nearest integer. A villager can provide partial compensation for beneficial ingredients even when the accuracy threshold is not met. Reputation is limited to the range 0–100.

The merchant is available after a non-final workday. Purchases reduce the player's gold and replenish their inventory.

- **Victory:** complete the final day with at least 50% reputation.
- **Game Over:** reputation falls below 50%.

### Random Customer Generation

The customer and request pools are shuffled at the start of each campaign. Daily queues contain the prescribed number of villagers and witches, but their arrival order is randomized. A character or request cannot occur twice on the same day, and the same character–request pair does not repeat during a campaign.

---

## 🧠 Object-Oriented Programming Principles

Alchemix implements the OOP principles covered throughout CENG201.

| Principle | Implementation in Alchemix |
| :--- | :--- |
| **Encapsulation** | Attributes such as gold, reputation, potion ingredients and stock are private and modified through controlled methods. |
| **Abstraction** | The abstract `Customer` class defines a common contract for customer interactions without specifying all customer-specific behavior. |
| **Inheritance** | `Villager` and `Witch` inherit from `Customer`; the specialized exceptions inherit from `GameException`. |
| **Polymorphism** | `GameManager` accesses customers through base-class pointers and invokes overridden reward, reputation and reaction methods at runtime. |
| **Composition** | `GameManager` owns its `Inventory`, `Shop`, `Potion`, `PotionBook` and `CustomerFactory` objects; each potion contains selected ingredients. |
| **Exception Handling** | Invalid mixtures, insufficient funds and unavailable ingredients generate custom exceptions handled by the GUI. |
| **Modularity & High Cohesion** | Each model has a focused responsibility, and the presentation layer remains separate from game state and rules. |

The use of a common customer interface makes it possible to introduce additional customer types without rewriting the core game management logic.

---

## ✅ Testing

Four assertion-based test executables are registered with CTest.

| Test | Coverage |
| :--- | :--- |
| `test_inventory_shop` | Inventory initialization, stock changes, purchases and exceptions |
| `test_potion_customer` | Potion validation, accuracy, rewards and customer behavior |
| `test_game_manager` | Random customer generation, game progression, transactions, reset and ending conditions |
| `test_campaign_rules` | Customer quotas, unique character–request pairs and win/lose thresholds |

The graphical interface is also checked through manual gameplay scenarios, including mode switching, potion feedback, day transitions, merchant purchases and result screens.

---

## 💻 Build & Run

### Requirements

- A C++11-compatible compiler
- Qt **5.15** development packages (Core, Gui and Widgets)
- CMake **3.16 or later**
- Qt Creator (recommended for graphical development)

### Using Qt Creator

1. Clone or download the repository.
2. Open **`Alchemix/CMakeLists.txt`** in Qt Creator.
3. Select a compatible desktop kit with Qt 5.15 and configure the project.
4. Set `Alchemix` as the executable target.
5. Click **Build** (`Ctrl + B`) and then **Run** (`Ctrl + R`).

### Using the Terminal

For Ubuntu or WSL, install the development requirements if needed:

```bash
sudo apt update
sudo apt install build-essential cmake qtbase5-dev qtbase5-dev-tools
```

From the repository root:

```bash
cmake -S Alchemix -B Alchemix/build -DBUILD_TESTING=ON
cmake --build Alchemix/build -j2
./Alchemix/build/Alchemix
```

Run the tests with:

```bash
ctest --test-dir Alchemix/build --output-on-failure
```

Alternatively, run the supplied test script:

```bash
bash Alchemix/run_tests.sh
```

> The GUI requires a graphical desktop session. On Windows using WSL, a graphical environment such as WSLg is needed. The project embeds its visual resources during compilation; no additional image installation is required.

## 👥 Contributors

| Contributor | Main responsibility |
| :--- | :--- |
| **Melek Candan** | Ingredient, inventory, shop and exception handling |
| **Zeynep Karaca** | Potion, potion request and customer models |
| **Rümeysa Kaymaz** | Game management, campaign progression and recipe book |
| **Büşra Dinç** | Qt graphical interface, visual design, resources and system integration |

---

<div align="center">

**✦ Mix wisely. Magic has consequences. ✦**

*CENG201 · Object-Oriented Programming · Group 11 · AYBU*

</div>
