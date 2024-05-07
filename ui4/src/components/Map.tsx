import { MapContainer, TileLayer, useMap, Marker, Popup } from 'react-leaflet'
import { StateContext } from '../state-provider';
import { useContext } from 'react';

export default function Map() {
    const state = useContext(StateContext);
    const pos: any = [state?.currentState?.lat || 0, state?.currentState?.long || 0];

    return (
        <MapContainer center={pos} zoom={13} scrollWheelZoom={false}>
            <TileLayer
                attribution='&copy; <a href="https://www.openstreetmap.org/copyright">OpenStreetMap</a> contributors'
                url="https://{s}.tile.openstreetmap.org/{z}/{x}/{y}.png"
            />
            <Marker position={pos}>
                <Popup>Current IMU location with offset</Popup>
            </Marker>
        </MapContainer>
    )
}