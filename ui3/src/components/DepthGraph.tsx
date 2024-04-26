import React, {useEffect, useRef, useState} from 'react';
import {
    Chart as ChartJS,
    CategoryScale,
    LinearScale,
    PointElement,
    LineElement,
    Title,
    Tooltip,
    Legend,
} from 'chart.js';
import { Line } from 'react-chartjs-2';
import GraphPoint from "../models/GraphPoint";
import {useTracked} from "../state";

ChartJS.register(
    CategoryScale,
    LinearScale,
    PointElement,
    LineElement,
    Title,
    Tooltip,
    Legend
);


export const options = {
    responsive: true,
    interaction: {
        mode: 'index' as const,
        intersect: false,
    },
    stacked: false,
    scales: {
        y: {
            type: 'linear' as const,
            display: true,
            position: 'left' as const,
            suggestedMin: -1000
        },
        x: {
            position: 'bottom' as const,
            display: false,
            grid: {
                display: false
            }
        },
        x1: {
            position: 'bottom' as const,
            display: false,
            grid: {
                display: false
            }
        }
    },
    plugins: {
        title: {
            display: true,
            text: 'Depth'
        },
        legend: {
            display: false,
        }
    }
};

export interface DepthGraphProps {
    maxRange: number,
    targetCurve: GraphPoint[],
    tunneledCurve: GraphPoint[]
}

export default (props: DepthGraphProps) => {
    const [state,] = useTracked();
    const chart = useRef(null) as any;

    useEffect(() => {
        chart.current.data.datasets.forEach((dataset: any) => {
            if (dataset.label === "Actual") {
                dataset.data = state.tunneledDepthCurve;
            }
        });
        chart.current.update('none');
    }, [state.tunneledDepthCurve])

    return (
        <>
            <Line ref={chart} options={options} data={
                {
                    labels: Array.from(Array(props.maxRange).keys()).map(x => x + 1),
                    datasets: [{
                        type: 'line' as const,
                        label: 'Target',
                        borderColor: '#6767ff',
                        backgroundColor: '#6767ff',
                        borderWidth: 3,
                        fill: false,
                        pointRadius: 1,
                        xAxisID: 'x',
                        data: props.targetCurve,
                        tension: 0.3
                    }, {
                        type: 'line' as const,
                        label: 'Actual',
                        borderColor: '#fa6161',
                        backgroundColor: '#fa6161',
                        borderWidth: 3,
                        fill: false,
                        pointRadius: 1,
                        xAxisID: 'x1',
                        data: [],
                        tension: 0.3
                    }]
                }
            } />
        </>
    )
}