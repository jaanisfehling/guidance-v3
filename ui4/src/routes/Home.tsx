import Map from "../components/Map";
import AltOverDistance from "../components/AltOverDistance";
import HDevOverDistance from "../components/HDevOverDistance";
import MainView from "../components/MainView";
import { useContext } from "react";
import { StateContext } from "../state-provider";


export default function Home() {
    const state = useContext(StateContext);

    return (
        <>
            <div className="h-[400px] grid grid-cols-3 gap-4 m-4">
                <div>
                    <p className="text-sm">Distance: {state?.navMode == "ins" ? state?.currentState?.ins_distance.toFixed(3) : state?.currentState?.ahrs_surface_distance.toFixed(3)} m</p>
                    <p className="text-sm">Distance remaining: {state?.navMode == "ins" ? state?.currentState?.ins_distance_remaining.toFixed(3) : state?.currentState?.ahrs_surface_distance_remaining.toFixed(3)} m</p>
                    <p className="text-sm">Altitude: {state?.navMode == "ins" ? state?.currentState?.alt.toFixed(3) : state?.currentState?.ahrs_z.toFixed(3)} m</p>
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
