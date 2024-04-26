import React from 'react';
import ReactDOM from 'react-dom/client';
import './index.css';
import App from './App';
import reportWebVitals from './reportWebVitals';
import {Provider} from "./state";
import {BrowserRouter, Route, Routes} from "react-router-dom";
import PathCreator from "./views/PathCreator";
import {Dashboard} from "./views/Dashboard";
import {Test} from "./views/Test";
import {Errors} from "./views/Errors";
import {SettingsPage} from "./views/SettingsPage";


const root = ReactDOM.createRoot(
  document.getElementById('root') as HTMLElement
);

root.render(
  <React.StrictMode>
      <link rel="stylesheet" href="https://unpkg.com/leaflet@1.9.3/dist/leaflet.css"
            integrity="sha256-kLaT2GOSpHechhsozzB+flnD+zUyjE2LlfWPgU04xyI="
            crossOrigin=""/>
    <Provider>
    <BrowserRouter>
      <Routes>
        <Route path="/" element={<App />}>
            <Route path="dashboard" element={<Dashboard />} />
            <Route path="create" element={<PathCreator />} />
            <Route path="test" element={<Test />} />
            <Route path={"errors"} element={<Errors />} />
            <Route path={"settings"} element={<SettingsPage />} />
        </Route>
      </Routes>
    </BrowserRouter>
    </Provider>
  </React.StrictMode>
);

// If you want to start measuring performance in your app, pass a function
// to log results (for example: reportWebVitals(console.log))
// or send to an analytics endpoint. Learn more: https://bit.ly/CRA-vitals
reportWebVitals();
