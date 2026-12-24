# AI access

The hub has a server for the [Model Context Protocol](https://modelcontextprotocol.io) at `http://<hub>/mcp`. Programs on your computer such as Claude Code, Claude Desktop and Gemini CLI can use it, at home or over your Tailscale network.

**Connect one:** open Settings, AI access, Connect an AI. Each program gets its own key, shown once, together with the line to paste. You can take a key back at any time.

## What an AI can do

| Tool | |
|---|---|
| `get_home`, `list_values`, `get_series`, `get_history`, `get_energy`, `list_packages`, `get_log` | Read values, prices, what values were, problems and use of memory |
| `package_guide`, `read_package` | Learn how packages are written |
| `propose_package` | Hand in a new package or a better version of one. Type `script` lands in the Lab |
| `list_automations`, `propose_automation` | See the automations, and suggest a new one or a better version of one. It is saved turned off, and takes the place of the old one when you turn it on |
| `set_value`, `set_settings` | Only with a key that you allowed to change things |

## What it can never do

- Read a password, or be asked for one: you type them on the hub's page.
- Run something it wrote. A proposal waits on the page until you have seen what it may contact and control, with its code, and pressed Install.
- Use any other part of the hub: the key only opens `/mcp`.

The apps on phones and on the web call from the company's own servers, so they cannot reach a hub at home. The connection at home is not encrypted, like the hub's page; over Tailscale it is.

## For developers

Stateless Streamable HTTP with plain JSON answers. Speaks version 2026-07-28 and, for earlier clients, 2025-11-25, 2025-06-18 and 2025-03-26. The code is `components/kopplo_core/src/mcp.cpp`.
