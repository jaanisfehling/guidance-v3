import { createContext, ReactNode, useEffect, useState } from "react";
import useWebSocket from "react-use-websocket";

export type State = {
    lat: number,
    lon: number,
    alt: number,
    heading: number,
    roll: number,
    pitch: number,
    ins_speed: number,
    ins_distance: number,
    ins_distance_remaining: number,
    ins_h_dev: number,
    ahrs_x: number,
    ahrs_y: number,
    ahrs_z: number,
    ahrs_h_dev: number,
    ahrs_speed: number,
    odometer_distance: number,
    ahrs_surface_distance: number,
    ahrs_surface_distance_remaining: number,
    offset_ahrs_x: number,
    offset_ahrs_y: number,
    offset_ahrs_z: number,
    offset_ahrs_surface_distance_remaining: number,
    heading_std_dev: number,
}

export type Odometer = {
    diameter_in_mm: number | null,
    pulses_per_revolution: number | null,

}

export type ReadyState = -1 | 0 | 1 | 2 | 3 | 4;

export type NavMode = "ins" | "ahrs" | "offset_ahrs";

export type StateContextType = {
    currentState: State | undefined,
    odometer: Odometer | undefined,
    setOdometer: (odom: Odometer) => void,
    history: State[],
    sendJsonMessage: (m: object) => void,
    readyState: ReadyState,
    imuReadyState: ReadyState,
    navMode: NavMode,
    setNavMode: (mode: NavMode) => void,
    mining: boolean,
    authToken: string | null,
    login: (token: string) => void,
} | null

export const StateContext = createContext<StateContextType>(null);

let address = "ws://" + window.location.host;
if (window.location.hostname === "localhost" && window.location.port === "5173") // Vite dev server
    address = "ws://localhost:9000";


export default function StateProvider({ children }: { children?: ReactNode }) {
    const { lastJsonMessage, sendJsonMessage, readyState } = useWebSocket<any>(address, {
        shouldReconnect: () => true,
        retryOnError: true,
        reconnectAttempts: 9999,
        reconnectInterval: 1000,
    });
    const [currentState, setCurrentState] = useState<State>();
    const [odometer, setOdometer] = useState<Odometer>({
        diameter_in_mm: null,
        pulses_per_revolution: null,
    });
    const [history, setHistory] = useState<State[]>([]);
    const [imuReadyState, setImuReadyState] = useState<ReadyState>(-1);
    const [navMode, setNavMode_] = useState<NavMode>(localStorage.getItem("nav_mode") as NavMode || "ahrs");
    const [mining, setMining] = useState<boolean>(false);
    const [authToken, setAuthToken] = useState<string | null>(null);

    function setNavMode(mode: NavMode) {
        setNavMode_(mode);
        localStorage.setItem("nav_mode", mode);
    }

    function login(token: string) {
        sendJsonMessage({
            action: "login",
            auth_token: token
        });
    }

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
            } else if (lastJsonMessage?.action === "mining_status") {
                setMining(lastJsonMessage.mining);
            } else if (lastJsonMessage?.action === "auth_status") {
                if (lastJsonMessage.authenticated) {
                    setAuthToken(lastJsonMessage.auth_token);
                } else {
                    alert("Wrong password");
                }
            }
        }
    }, [lastJsonMessage]);

    useEffect(() => {
        if (readyState != 1)
            setImuReadyState(-1);
    }, [readyState]);

    return (
        <StateContext.Provider value={{ currentState, odometer, setOdometer, history, sendJsonMessage, readyState, imuReadyState, navMode, setNavMode, mining, authToken, login }}>
            {children}
        </StateContext.Provider>
    )
}