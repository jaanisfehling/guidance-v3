# guidance-v3

The Repository which contains the server and client code of the guidance/navigation solution for the 2025 Not-A-Boring Competition.

## Architecure

![Architecture](architecture.jpeg)

## Development

Read the according README's in `server` and `ui4` on how to start the server and client.

## Messages sent from server to client

Messages are exchanged via Websocket (`ws://`) in JSON. The url path is the root (`/`).

### Regular State update

This is send as often as the server receives new data from the IMU, so configure the frequency on the IMU outputs page.

```json
{
    action: "state_update"
    lat: number,
    long: number,
    alt: number,
    heading: number,
    roll: number,
    pitch: number,
    speed: number,
    distance: number,
    distance_remaining: number,
    h_dev: number
}
```

### State History

When a client connects, they will receive the complete history of states.

```json
{
    action: "state_history",
    history: [
        {
            lat: number,
            long: number,
            alt: number,
            heading: number,
            roll: number,
            pitch: number,
            speed: number,
            distance: number,
            distance_remaining: number,
            h_dev: number
        },
        ...
    ]
}
```

### IMU Connection status

This is send to every client when they connect, aswell as every time the IMU connection status changes.

```json
{
    action: "imu_connection_status",
    status: -1 | 0 | 1 | 2 | 3
}
```

Where:\
-1 = Uninstantiated\
0 = Connecting\
1 = Connected\
2 = Closing\
3 = Closed

## Messages sent from client to server

### Set start

The Server automatically sets the first position it receives from the IMU as start state. To overwrite this start state, the client can send this message at any time:

```json
{
    action: "set_start"
}
```

### Set target

For some features, it is required to set the target position. For convinience, the client does not send GPS coordinates as a target point to the server, but instead a distance from the start position in meters, the azimuth from the start position and the relative change in depth (meters):

```json
{
    action: "set_target",
    distance: number,
    azimuth: number,
    depth: number
}
```
