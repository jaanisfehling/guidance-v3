import { useContext } from 'react';
import Plot from 'react-plotly.js';
import { StateContext, StateContextType } from '../state-provider';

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
        return state.history.map(s => s.ins_h_dev);
    } else if (state.navMode == "ahrs") {
        return state.history.map(s => s.ahrs_h_dev);
    } else if (state.navMode == "offset_ahrs") {
        return state.history.map(s => s.offset_ahrs_y);
    }
    return [];
}

export default function HDevOverDistance() {
    const state = useContext(StateContext);

    return (
        <Plot data={[{
            x: getX(state),
            y: getY(state),
            type: 'scatter',
        }]}
            layout={{
                margin: {
                    l: 0,
                    r: 0,
                    b: 0,
                    t: 0
                },
                xaxis: {
                    title: "Distance (m)",
                    autorange: true,
                    autorangeoptions: {
                        include: 5
                    }
                },
                yaxis: {
                    title: "Horizontal Deviation (m)",
                    autorange: true,
                    autorangeoptions: {
                        include: -2.5
                    }
                },
            }}
        />
    )
}