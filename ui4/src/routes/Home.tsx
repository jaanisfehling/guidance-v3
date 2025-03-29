import Map from "../components/Map";
import AltOverDistance from "../components/AltOverDistance";
import HDevOverDistance from "../components/HDevOverDistance";
import MainView from "../components/MainView";
import { useContext } from "react";
import { StateContext, StateContextType } from "../state-provider";

function getDistance(state: StateContextType): string | undefined {
    if (state?.navMode == "ins") {
        return state.currentState?.ins_distance.toFixed(3);
    } else if (state?.navMode == "ahrs") {
        return state.currentState?.ahrs_surface_distance.toFixed(3);
    } else if (state?.navMode == "offset_ahrs") {
        return state.currentState?.offset_ahrs_x.toFixed(3);
    }
}

function getRemainingDistance(state: StateContextType): string | undefined {
    if (state?.navMode == "ins") {
        return state.currentState?.ins_distance_remaining.toFixed(3);
    } else if (state?.navMode == "ahrs") {
        return state.currentState?.ahrs_surface_distance_remaining.toFixed(3);
    } else if (state?.navMode == "offset_ahrs") {
        return state.currentState?.offset_ahrs_surface_distance_remaining.toFixed(3);
    }
}

function getAltitude(state: StateContextType): string | undefined {
    if (state?.navMode == "ins") {
        return state.currentState?.alt.toFixed(3);
    } else if (state?.navMode == "ahrs") {
        return state.currentState?.ahrs_z.toFixed(3);
    } else if (state?.navMode == "offset_ahrs") {
        return state.currentState?.offset_ahrs_z.toFixed(3);
    }
}

function getSpeed(state: StateContextType): string | undefined {
    let speed_m_s: number | undefined = 0;
    if (state?.navMode == "ins") {
        speed_m_s = state.currentState?.ins_speed;
    } else {
        speed_m_s = state?.currentState?.ahrs_speed;
    }
    if (speed_m_s == null || speed_m_s == undefined || isNaN(speed_m_s) || !isFinite(speed_m_s)) {
        return undefined;
    }
    return (speed_m_s * 60000).toFixed(3);
}

export default function Home() {
    const state = useContext(StateContext);

    return (
        <>
            <div className="h-[600px] grid grid-cols-3 gap-4 m-4">
                <div>
                    <p className="text-md">Distance: {getDistance(state)} m</p>
                    <p className="text-md">Odometer Distance: {state?.currentState?.odometer_distance.toFixed(3)} m</p>
                    <p className="text-md">Distance remaining: {getRemainingDistance(state)} m</p>
                    <p className="text-md">Altitude: {getAltitude(state)} m</p>
                    <p className="text-md">Speed: {getSpeed(state)} m/min</p>
                </div>
                <MainView />
                <div>
                    <p className="text-md text-right">Heading: {state?.currentState?.heading.toFixed(3)}°</p>
                    <p className="text-md text-right">Roll: {state?.currentState?.roll.toFixed(3)}°</p>
                    <p className="text-md text-right">Pitch: {state?.currentState?.pitch.toFixed(3)}°</p>
                    <p className="text-md text-right">Heading Std. Dev.: {state?.currentState?.heading_std_dev.toFixed(3)}°</p>
                </div>
            </div>
            <div className="grid grid-cols-2 gap-4 m-4">
                <div>
                    <AltOverDistance />
                </div>
                <div>
                    <HDevOverDistance />
                </div>
                <div className="h-80">
                    <Map />
                </div>
            </div>
        </>
    )
}
