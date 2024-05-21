import { useContext, useEffect, useState } from "react";
import { Link } from "react-router-dom";
import { StateContext } from "../state-provider";

export default function Header() {
    const state = useContext(StateContext);
    const [readyState, setReadyState] = useState<string>("Not connected");
    const [statusColor, setStatusColor] = useState<string>("bg-red-500");

    useEffect(() => {
        switch (state?.readyState) {
            case -1:
                setReadyState("Not connected");
                setStatusColor("bg-red-500");
                break;
            case 0:
                setReadyState("Connecting...");
                setStatusColor("bg-yellow-500");
                break;
            case 1:
                setReadyState("Connected");
                setStatusColor("bg-green-500");
                break;
            case 2:
                setReadyState("Closing");
                setStatusColor("bg-yellow-500");
                break;
            case 3:
                setReadyState("Closed");
                setStatusColor("bg-red-500");
                break;
            default:
                setReadyState("Unknown");
                setStatusColor("bg-red-500");
                break;
        }
    }, [state?.readyState])

    return (
        <header className="sticky top-0 z-40">
            <div className="flex items-center justify-between h-14 px-4 border-b border-gray-400 shadow-xl">
                <Link to="/">
                    <img src="/logo_full_black.svg" height="44" width="190" />
                </Link>
                <div className={"w-40 p-2 rounded text-center " + statusColor}>
                    <p>{readyState}</p>
                </div>
                <div className="flex space-x-10 mr-4">
                    <Link to="/setup">Setup</Link>
                    <a href="http://192.168.36.160" target="_blank">IMU</a>
                </div>
            </div>
        </header>
    )
}