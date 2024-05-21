import { useContext } from "react";
import { StateContext } from "../state-provider";

export default function Setup() {
    const state = useContext(StateContext);

    function handleSubmit(e: any) {
        event?.preventDefault();
        state?.sendJsonMessage({
            action: "set_target",
            distance: parseInt(e.target.distance.value),
            azimuth: parseInt(e.target.azimuth.value),
            depth: parseInt(e.target.depth.value)
        });
        console.log("Set target", e.target.distance.value, e.target.azimuth.value, e.target.depth.value);
    }

    return (
        <div className="h-full flex flex-col space-y-7 items-center justify-center">
            <button onClick={() => state?.sendJsonMessage({action: "set_start"})} className="p-2 border-2 border-gray-400 rounded bg-gray-200 hover:bg-gray-300">Set Start</button>
            <form onSubmit={handleSubmit} className="flex flex-col space-y-2">
                <input className="h-10 border-2 p-0.5 rounded-sm" id="distance" type="number" placeholder="Distance in m" required/>
                <input className="h-10 border-2 p-0.5 rounded-sm" id="azimuth" type="number" placeholder="Azimuth in °" required/>
                <input className="h-10 border-2 p-0.5 rounded-sm" id="depth" type="number" placeholder="Relative depth in m" required/>
                <button className="m-auto p-2 border-2 border-gray-400 rounded bg-gray-200 hover:bg-gray-300">Set Target</button>
            </form>
        </div>
    )
}