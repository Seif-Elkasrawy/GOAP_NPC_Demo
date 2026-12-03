# GOAP NPC Demo (thesis fork)

This is a fork of [narratech/GOAP_NPC_Demo](https://github.com/narratech/GOAP_NPC_Demo), used as the test and showcase project for my Master's thesis on extending the GOAP NPC plugin for cooperative multi-agent planning (Master's in Visual Informatics, Faculty of Informatics, Masaryk University). It runs on Unreal Engine 5.7 and contains a copy of my fork of the plugin, [Seif-Elkasrawy/GOAP_NPC](https://github.com/Seif-Elkasrawy/GOAP_NPC), in `Plugins/GOAP`. The plugin's README describes the features in detail; this one describes the scenarios and how to use them.

Seifeldin Elkasrawy, Masaryk University

The original README is preserved at the end of this file.

---

## Opening the project

1. Install Unreal Engine 5.7 and Visual Studio with the C++ game development workload.
2. Right-click `GOAPNPCDemo.uproject` and choose **Generate Visual Studio project files**.
3. Open the generated `.sln` and build, or double-click the `.uproject` and let the editor build the modules.

The project has two C++ modules: `TFG` (the original template module, including the player controller with the showcase keys) and `MastersDemo` (thesis-specific actors such as `AGOAPKeyDoor` and `AGOAPCounterObject`).

## Scenarios

| Map | What it shows |
|---|---|
| `DemoMap` | The three-agent key-door scenario: two agents place keys in a two-socket door, the door broadcasts `doorOpen`, and a third agent, who had no plan until then, collects the coin. The `OpenDoorAndGetCoin` objective completes when all three tasks have. |
| `Demo2Map` | Failure handling on the key door: one agent can break doors and the other cannot. A jammed door makes `OpenDoor` fail, the failure penalty switches the plan to `BreakDoor` where the agent can use it, an agent that cannot gives up after `maxFailuresPerGoal` failures, and the coordinator hands its task to the other agent. |
| `DemoMapPreemption` | `DemoMap` with preemption enabled. **P** adds a high-priority task that takes the closest agent away from its current task and sends it to the closest character; the interrupted task is resumed once an agent is free. |
| `HeistDemoMap` | The bank heist (below): twelve agents, every coordinator feature in one scenario. |

### The bank heist

A crew of twelve waits outside a bank. Two distractors walk in first. When both have arrived, the scene counter announces `sceneCaused`, and the rest of the crew enters together and splits into roles as each agent finishes entering. One agent hacks the alarm (`alarmOff`). Another fetches a keycard, opens the locked room and hacks the vault system (`vaultSystemDown`). The safecracker cracks the vault (`vaultOpen`), five runners carry money to the getaway vehicle (`bagsLoaded`), the driver leaves, and the remaining crew exits. The `BankHeist` objective completes when the last of its 17 tasks has completed.

Things to try while it runs:

- **J at the vault door** before the safecracker arrives: `CrackVault` fails on the jam, the failure penalty makes `DrillVault` the cheapest plan, and the agent with `bCanDrill` opens the vault with it.
- **K near a working agent**: the coordinator detects the loss and gives the task to another agent; with preemption on, it takes an agent from a lower-priority task (runner tasks have priority 6, exit tasks 4). Kill runners only before they have picked up money; a pile that is already taken cannot be collected again.
- **K on an agent heading for the exit**: its exit task is reassigned, often to an agent that has already escaped. That agent's world state already satisfies the goal, so the task completes at once and the objective still reaches 17/17 with fewer crew out. This is a known limitation: completion is tracked per task goal, not per agent.
- **O**: fails the `BankHeist` objective. Agents already working finish, but no more of its tasks are handed out.
- **G** to watch labels and task markers, and the Visual Logger to replay the run afterwards.

The phases are linked only by broadcast atoms: an agent whose plan needs a fact that is not yet true finds no plan and waits until an object announces it.

## Controls

The keys work in Play In Editor.

| Key | Action | Where |
|---|---|---|
| K | Destroy the GOAP agent nearest to the player (pawn and controller). The coordinator reassigns its task. | Any map |
| J | Jam or unjam the key door nearest to the player. Agents are not told; they find out when an action fails. | Any map |
| G | Cycle debug drawing: off, compact, full. | Any map |
| H | Reload the current level. | Any map |
| P | Add a high-priority task at run time (tests preemption). On `DemoMapPreemption` it sends the closest agent to the closest character; on `HeistDemoMap` it adds a priority-20 vault-cracking task. | `DemoMapPreemption`, `HeistDemoMap` |
| O | Fail the `BankHeist` objective. | `HeistDemoMap` |
| C | Reset the goal of the failure-test agent. | `Demo2Map` |
| Z / X | Original demo: set the goal to Get Coin / Follow Character. | `DemoMap` |

Console commands (`~`):

- `DestroyPawnByName <name> [true]` destroys the first pawn whose name contains the text; `true` also destroys its controller.
- `SetDoorJammed <door name> <true|false>` jams or unjams a door by name.

Console variables (all default to 0 except `GOAP.EventDrivenReplanning`):

| Variable | Effect |
|---|---|
| `GOAP.DebugDraw` | 0 off; 1 status labels and task markers; 2 adds action, plan step, failures, goal and a line to the target |
| `GOAP.EventDrivenReplanning` | 1 (default) replan only on events; 0 replan on every call |
| `GOAP.LogSquad` | Coordinator events |
| `GOAP.LogActions` | Action results and replan requests |
| `GOAP.LogStats` | Planner expansions and time per plan |
| `GOAP.LogNodes`, `GOAP.LogCandidates` | Expanded nodes; accepted and rejected candidate actions |

The Visual Logger (Tools > Debug > Visual Logger, press Start before playing) records agent events under `LogGOAPAgent` and coordinator events under `LogGOAPSquad`.

## Benchmarks

For performance measurements, keep the logging variables and `GOAP.DebugDraw` at 0, do not record in the Visual Logger, and set the crew's walk speed range in `MyGOAPNPC` to a single value so runs are comparable. Planner and coordinator work is visible in Unreal Insights through CPU trace scopes, and the CSV Profiler category `GOAP` records per-frame statistics (`csvprofile start` / `csvprofile stop`).

## License

MIT, see [LICENSE](LICENSE). Original work copyright Narratech Laboratories; modifications copyright Seifeldin Elkasrawy.

---

# Original README

# GOAP NPC Plugin DEMO

Hi there!

We are a group of students from the Faculty of Computer Science at the Complutense University of Madrid. We have developed, as part of our final degree project, a plugin for Unreal Engine 4 called GOAP NPC. This plugin aims to help with the creation of Artificial Intelligence on Non-Player Characters, based on using a Goal Oriented Action Planning (GOAP) architecture.

Most developers usually use Behavior Trees to decide what the NPCs can do. It is very intuitive and easy to get started with. However, as the complexity of the scenario grows, it becomes really hard to handle. That's when GOAP comes into play. One of the most important differences with Behavior Trees is the ability of GOAP to react to external changes and dynamically modify the plan during runtime. You can obtain more information about GOAP [here](http://alumni.media.mit.edu/~jorkin/GOAP_draft_AIWisdom2_2003.pdf).

Currently we are contacting developers who have a minimum of knowledge about developing videogames with Blueprints on Unreal Engine to ask for help in testing our tool and sharing their experience. The test involves the creation by the developer of a simple controller for a NPC with a few actions and both kind of planners (first with Behavior Trees, and then using GOAP). You can access the survey [here](https://forms.gle/i9UivkxC117v6Eci8).

We greatly appreciate the help that you can provide us. It will be very useful to contribute to the improvement of our plugin, and to help everyone to better understand the usefulness of AI planning tools. If you have any questions or want to know more about it, please contact us by [email](info@narratech.com).

Thank you very much!
- Diego Romero, Mario Sanchez & Jose Manuel Sierra

## To open the project

1. Right click on the .uproject file and choose the "Generate Visual Studio project files" option.
2. Wait for the .sln file to be generated and run it.
3. While everything is loading in Visual Studio, you can open the project in Unreal or launch from VS.
  1. Right click on the .uproject file and choose the "Generate Visual Studio project files" option.
  2. Wait for the .sln file to be generated and run it.
  3. While everything is loading in Visual Studio, you can open the project in Unreal or launch from VS.