import { useContext, useState } from 'react';
import Plot from 'react-plotly.js';
import { StateContext, StateContextType } from '../state-provider';
import Warning from './Warning';

function getX(state: StateContextType): number[] {
    if (!state)
        return [];
    if (state.navMode == "ins") {
        return state.history.map(s => s.ins_distance);
    } else if (state.navMode == "ahrs") {
        return state.history.map(s => s.ahrs_surface_distance);
    } else if (state.navMode == "offset_ahrs") {
        return state.history.map(s => s.offset_ahrs_x);
    }
    return [];
}

function getY(state: StateContextType): number[] {
    if (!state)
        return [];
    if (state.navMode == "ins") {
        return state.history.map(s => s.alt);
    } else if (state.navMode == "ahrs") {
        return state.history.map(s => s.ahrs_z);
    } else if (state.navMode == "offset_ahrs") {
        return state.history.map(s => s.offset_ahrs_z);
    }
    return [];
}
function getCurrentZ(state: StateContextType): number {
    let z_dev = 0;
    if (!state) {
        z_dev = 0;
    }
    else if (state.currentState && state.navMode == "ins") {
        z_dev = state.currentState.alt;
    } else if (state.currentState && state.navMode == "ahrs") {
        z_dev = state.currentState.ahrs_z;
    } else if (state.currentState && state.navMode == "offset_ahrs") {
        z_dev = state.currentState.offset_ahrs_z;
    }
    return z_dev;

}

export default function AltOverDistance() {
    const state = useContext(StateContext);
    const [warningVisible, setWarningVisible] = useState(false);
    return (
        <>
            {(getCurrentZ(state) > 0.15 || getCurrentZ(state) < -0.15) != warningVisible ? setWarningVisible(!warningVisible) : null}
            {warningVisible && <Warning>
                Warning: The current vertical deviation {getCurrentZ(state).toFixed(3)}m exceeds the optimal range
            </Warning>}
            <Plot data={[{
                x: getX(state),
                y: getY(state),
                type: 'scatter',
            }]}
                layout={{
                    margin: {
                        l: 40,
                        r: 40,
                        b: 40,
                        t: 40
                    },
                    xaxis: {
                        title: "Distance (m)",
                        autorange: true,
                        autorangeoptions: {
                            include: 5
                        }
                    },
                    yaxis: {
                        title: "Altitude (m)",
                        autorange: true,
                        autorangeoptions: {
                            include: -5
                        }
                    },
                }}
            />
        </>
    )
}