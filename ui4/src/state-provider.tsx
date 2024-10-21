import { createContext, ReactNode, useEffect, useState } from "react";
import useWebSocket from "react-use-websocket";

export type State = {
    lat: number,
    lon: number,
    alt: number,
    heading: number,
    roll: number,
    pitch: number,
    speed: number,
    distance: number,
    distance_remaining: number,
    h_dev: number,
    ahrs_x: number,
    ahrs_y: number,
    ahrs_z: number,
    ahrs_h_dev: number,
    ahrs_speed: number,
    heading_std_dev: number,
}

export type ReadyState = -1 | 0 | 1 | 2 | 3 | 4;

export type StateContextType = {
    currentState: State | undefined,
    history: State[],
    sendJsonMessage: (m: object) => void,
    readyState: ReadyState,
    imuReadyState: ReadyState,
    navMode: "ins" | "ahrs",
    setNavMode: (mode: "ins" | "ahrs") => void,
} | null

export const StateContext = createContext<StateContextType>(null);

export default function StateProvider({ children }: { children?: ReactNode }) {
    const { lastJsonMessage, sendJsonMessage, readyState } = useWebSocket<any>("ws://" + window.location.host, {
        shouldReconnect: () => true,
        retryOnError: true,
        reconnectAttempts: 9999,
        reconnectInterval: 1000,
    });
    const [currentState, setCurrentState] = useState<State>();
    const [history, setHistory] = useState<State[]>([]);
    const [imuReadyState, setImuReadyState] = useState<ReadyState>(-1);
    const [navMode, setNavMode] = useState<"ins" | "ahrs">("ahrs");

    useEffect(() => {
        if (lastJsonMessage) {
            if (lastJsonMessage?.action === "state_update") {
                setCurrentState(lastJsonMessage);
                setHistory(prev => [...prev, lastJsonMessage]);
            } else if (lastJsonMessage?.action === "state_history") {
                setHistory(lastJsonMessage.history);
                setCurrentState(lastJsonMessage.history[lastJsonMessage.history.length - 1]);
            } else if (lastJsonMessage?.action === "imu_connection_status") {
                setImuReadyState(lastJsonMessage.status);
            }

        }
    }, [lastJsonMessage]);

    useEffect(() => {
        if (readyState != 1)
            setImuReadyState(-1);
    }, [readyState]);

    return (
        <StateContext.Provider value={{ currentState, history, sendJsonMessage, readyState, imuReadyState, navMode, setNavMode }}>
            {children}
        </StateContext.Provider>
    )
}