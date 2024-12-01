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

export default function Home() {
    const state = useContext(StateContext);

    return (
        <>
            <div className="h-[600px] grid grid-cols-3 gap-4 m-4">
                <div>
                    <p className="text-sm">Distance: {getDistance(state)} m</p>
                    <p className="text-sm">Odometer Distance: {state?.currentState?.odometer_distance.toFixed(3)} m</p>
                    <p className="text-sm">Distance remaining: {getRemainingDistance(state)} m</p>
                    <p className="text-sm">Altitude: {getAltitude(state)} m</p>
                    <p className="text-sm">Speed: {state?.navMode == "ins" ? state?.currentState?.ins_speed.toFixed(3) : state?.currentState?.ahrs_speed.toFixed(3)} m/s</p>
                </div>
                <MainView />
                <div>
                    <p className="text-sm text-right">Heading: {state?.currentState?.heading.toFixed(3)}°</p>
                    <p className="text-sm text-right">Roll: {state?.currentState?.roll.toFixed(3)}°</p>
                    <p className="text-sm text-right">Pitch: {state?.currentState?.pitch.toFixed(3)}°</p>
                    <p className="text-sm text-right">Heading Std. Dev.: {state?.currentState?.heading_std_dev.toFixed(3)}°</p>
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
