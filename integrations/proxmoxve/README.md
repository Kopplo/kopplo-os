# Proxmox VE

Proxmox VE: load of the servers, and whether each virtual machine and container runs. They can be started and shut down.

**In Home Assistant:** [Proxmox VE](https://www.home-assistant.io/integrations/proxmoxve/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Network and computers  
**Reached:** At home, read now and then

## Supported devices

Proxmox VE.

## Prerequisites

In Proxmox: *Datacenter, Permissions, API Tokens*, make a token, and give it the role *PVEAuditor* for reading. To start and shut down it also needs *VM.PowerMgmt*.

## Configuration

1. On the hub's page or its screen, open **Integrations** and press **Add integration**.
2. Search for **Proxmox VE** and press **Add**.
3. Fill in what is asked for below and save.

### Settings

- **Address of the server**: The IP address, such as `192.168.1.50`, or the name on the home network. Let the router always give the device the same address.
- **Token ID, such as hub@pve!kopplo**
- **Token secret**: Kept on the hub only, and never shown again.
- **Read every (seconds)**: How often the values are read. From 15 to 3600, 60 from the start.

Everything can be changed later, without adding it again. For one more, press **Add another** on its card.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

### Sensors

- **Processor** (%)
- **Memory used** (%)
- **Disk used** (%)

### Binary sensors

- **Running**: on while it runs

### Switches

- **Running**

## Examples

Get a message when something is down.

## Data updates

The hub asks the device for new values every 60 seconds unless you choose otherwise. What you change is sent at once, and the values are read again right after. When the device does not answer, the hub asks less and less often until it does, and shows the values as unavailable instead of old ones.

## Differences from Home Assistant

Home Assistant's *Proxmox VE* shows more about each machine, its backups and storage, and has buttons for restart, stop and snapshots. Here a switch starts it or asks it to shut down.

## Troubleshooting

### The device does not answer

1. Check that it is on, and on the same network as the hub. A guest network is often kept apart.
2. Compare the address with the one in your router.

### The login is refused

Type *Token secret* again in the settings. A space at the end or a key that has run out is the usual reason.

### Find a fault

Open **Settings, Log, Find a fault** and choose this one. For half an hour the hub writes down what is asked and answered, without passwords. The log can be saved as a file and sent with a report.

## Removing

Open **Integrations**, choose **Proxmox VE** and press **Remove**. Its values disappear from the home page; automations that use them stop until you choose others. Nothing is changed in the device or the account.
